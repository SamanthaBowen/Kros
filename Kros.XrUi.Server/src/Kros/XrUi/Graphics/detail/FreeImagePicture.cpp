/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "FreeImagePicture.hpp"

#include <cstdio>
#include <fstream>
#include <FreeImagePlus.h>

#include <Kros/Utils/array_view.hpp>
#include <Kros/Utils/Geometry/BoostExtension/qvm_units.hpp>

#include <Kros/Aux/Graphics/Colors/IccTransform.hpp>

#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi::Graphics;
using namespace Kros::XrUi::Graphics::detail;
using namespace Kros::XrUi::Reference;

namespace
{
	uint32_t ReadStdIo(void *buffer, uint32_t size, uint32_t count, fi_handle handle)
	{
		istream *stdIo = dynamic_cast<istream*>((ios*)(handle));
		uint32_t result;

		stdIo->read((char*)(buffer), size_t(size) * size_t(count));
		// TODO: Set result to something correct.
		result = count;

		return result;
	}

	uint32_t WriteStdIo(void *buffer, uint32_t size, uint32_t count, fi_handle handle)
	{
		ostream *stdIo = dynamic_cast<ostream*>((ios*)(handle));
		size_t writeSize = size_t(size) * size_t(count);

		stdIo->write((char*)(buffer), writeSize);

		return count;
	}

	int32_t SeekStdIo(fi_handle handle, int64_t offset, int32_t origin)
	{
		istream *stdIo = dynamic_cast<istream*>((ios*)(handle));
		ios_base::seekdir seekDir;
		int32_t result;

		switch (origin)
		{
			case SEEK_SET:
				seekDir = ios_base::beg;
				break;
			case SEEK_CUR:
				seekDir = ios_base::cur;
				break;
			case SEEK_END:
				seekDir = ios_base::end;
				break;
			default:
				return -1;
		}

		if (stdIo->seekg(offset, seekDir))
			result = 0;
		else
			result = -1;

		return result;
	}

	int64_t TellStdIo(fi_handle handle)
	{
		istream *stdIo = dynamic_cast<istream*>((ios*)(handle));
		int64_t result;

		result = stdIo->tellg();
		return result;
	}

	FreeImageIO gStdIo
	{
		ReadStdIo,
		WriteStdIo,
		SeekStdIo,
		TellStdIo
	};
}

struct FreeImagePicture::FreeImageImpl
{
	unique_ptr<istream> Stream;
	fipImage Image;

	FreeImageImpl(unique_ptr<istream> &&stream) :
		Stream(move(stream))
	{
		if
		(
			!Image.loadFromHandle
			(
				&gStdIo,
				static_cast<ios*>(Stream.get())
			)
		)
			throw runtime_error("Failed to load picture file.");
	}

	template <typename... Args>
	FreeImageImpl(Args&&... args) :
		Stream(nullptr),
		Image(move<Args>(args)...)
	{
	}
};

FreeImagePicture::FreeImagePicture(unique_ptr<istream> &&stream)
{
	mImpl = new FreeImageImpl(move(stream));
}

FreeImagePicture::FreeImagePicture(filesystem::path filePath) :
	FreeImagePicture(make_unique<ifstream>(move(filePath)))
{
}

FreeImagePicture::FreeImagePicture(FreeImageImpl *impl) :
	mImpl(impl)
{
}

FreeImagePicture::~FreeImagePicture()
{
	if (mImpl)
		delete mImpl;
}

shared_ptr<RasterPicture> FreeImagePicture::Rasterize(Density minimumPixelDensity) const
{
	const auto currentPixelDensityOpt = GetPixelDensity();

	if (!currentPixelDensityOpt)
		throw logic_error("Pictures with no set pixel density can't be rasterized to a target minimumPixelDensity.");

	const auto &currentPixelDensity = *currentPixelDensityOpt;

	auto clone =
		shared_ptr<FreeImagePicture>
		(
			new FreeImagePicture
			(
				new FreeImageImpl(mImpl->Image)
			)
		);

	if
	(
		min(X(currentPixelDensity), Y(currentPixelDensity)) < minimumPixelDensity
	)
	{
		vec<double, 2> targetSize =
			*GetPhysicalSize() * minimumPixelDensity;

		clone->mImpl->Image.rescale(X(targetSize), Y(targetSize), FILTER_BOX);
	}

	return clone;
}

optional<vec<FreeImagePicture::Density, 2>> FreeImagePicture::GetPixelDensity() const
{
	return
		vec<FreeImagePicture::Density, 2>
		{
			mImpl->Image.getHorizontalResolution() * (1.0/cm),
			mImpl->Image.getVerticalResolution() * (1.0/cm)
		};
}

vec<size_t, 2> FreeImagePicture::GetResolution() const
{
	return { mImpl->Image.getWidth(), mImpl->Image.getHeight() };
}

shared_ptr<const IccProfile> FreeImagePicture::GetIccProfile() const
{
	auto freeImageIccProfile = FreeImage_GetICCProfile(mImpl->Image);

	if (freeImageIccProfile)
	{
		if (freeImageIccProfile->data)
			return make_shared<IccProfile>(array_view<byte>((byte*)(freeImageIccProfile->data), freeImageIccProfile->size));
		else
			return nullptr;
	}
	else
		return nullptr;
}

shared_ptr<const IccProfile> FreeImagePicture::GetEffectiveIccProfile() const
{
	if (auto iccProfile = GetIccProfile())
		return iccProfile;
	else
		return IccProfile::GetSrgbProfile();
}

void FreeImagePicture::FillBuffer(Colora (&buffer)[]) const
{
	auto profile = GetEffectiveIccProfile();
	auto converter = profile->GetConverterToColor<Rgba<float>>();

	fipImage image = mImpl->Image;
	image.convertToRGBAF();

	auto width = image.getWidth();
	auto height = image.getHeight();

	for (decltype(height) y = 0; y < height; ++y)
	{
		auto scanline = reinterpret_cast<Rgba<float>(*)[]>(image.getScanLine(y));

		converter
		(
			*scanline,
			*reinterpret_cast<Colora(*)[]>(&buffer[y * width]),
			width
		);
	}
}

template <typename T>
void FreeImagePicture::FillBufferImpl(GamutTarget gamutTarget, T (&buffer)[]) const
{
	auto profile = GetEffectiveIccProfile();
	IccTransform<Rgba<float>, T> transform
		(*profile, gamutTarget.IccProfile, gamutTarget.RenderingIntent);

	fipImage image = mImpl->Image;
	image.convertToRGBAF();

	auto width = image.getWidth();
	auto height = image.getHeight();

	for (decltype(height) y = 0; y < height; ++y)
	{
		auto scanline = reinterpret_cast<Rgba<float>(*)[]>(image.getScanLine(y));

		transform
		(
			*scanline,
			*reinterpret_cast<T(*)[]>(&buffer[y * width]),
			width
		);
	}
}

void FreeImagePicture::FillBuffer(GamutTarget gamutTarget, Rgba<uint8_t> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void FreeImagePicture::FillBuffer(GamutTarget gamutTarget, Rgba<uint16_t> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void FreeImagePicture::FillBuffer(GamutTarget gamutTarget, Rgba<float> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void FreeImagePicture::FillBuffer(GamutTarget gamutTarget, Rgb<uint8_t> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void FreeImagePicture::FillBuffer(GamutTarget gamutTarget, Rgb<uint16_t> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void FreeImagePicture::FillBuffer(GamutTarget gamutTarget, Rgb<float> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}
