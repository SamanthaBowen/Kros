#include "RasterPicture.hpp"

#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_operations.hpp>

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::XrUi::Graphics;

namespace
{
	template <typename Dst>
	Dst Convert(const IccConverter<Colora, Dst> &converter, const Colora &color)
	{
		return converter(color);
	}

	template <typename Dst>
	Dst Convert(const IccConverter<Color, Dst> &converter, const Colora &color)
	{
		return converter(Color(color));
	}
}

template <typename T>
void RasterPicture::FillBufferImpl(GamutTarget gamutTarget, T (&buffer)[]) const
{
	size_t pixelCount = GetPixelCount();
	unique_ptr<Colora[]> bufferColors = unique_ptr<Colora[]>(new Colora[pixelCount]);
	auto converter = gamutTarget.IccProfile.GetConverterFromColor<T>(gamutTarget.RenderingIntent);

	FillBuffer(*reinterpret_cast<Colora(*)[]>(bufferColors.get()));

	for (size_t i = 0; i < pixelCount; ++i)
		buffer[i] = Convert(converter, bufferColors[i]);
}

optional<vec<RasterPicture::Length, 2>> RasterPicture::GetPhysicalSize() const
{
	if (const auto pixelDensity = GetPixelDensity())
	{
		const auto pixelSize = GetResolution();

		return
			vec<Length, 2>
			{
				double(X(pixelSize)) / X(*pixelDensity),
				double(Y(pixelSize)) / Y(*pixelDensity)
			};
	}
	else
		return nullopt;
}

size_t RasterPicture::GetPixelCount() const
{
	auto resolution = GetResolution();

	return X(resolution) * Y(resolution);
}

void RasterPicture::FillBuffer(GamutTarget gamutTarget, Rgba<uint8_t> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void RasterPicture::FillBuffer(GamutTarget gamutTarget, Rgba<uint16_t> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void RasterPicture::FillBuffer(GamutTarget gamutTarget, Rgb<float> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void RasterPicture::FillBuffer(GamutTarget gamutTarget, Rgb<uint8_t> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void RasterPicture::FillBuffer(GamutTarget gamutTarget, Rgb<uint16_t> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void RasterPicture::FillBuffer(GamutTarget gamutTarget, Rgba<float> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}
