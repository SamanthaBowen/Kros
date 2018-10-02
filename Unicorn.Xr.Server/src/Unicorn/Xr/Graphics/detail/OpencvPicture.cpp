#include "OpencvPicture.hpp"

#include <opencv2/imgproc.hpp>
#include <opencv2/imgcodecs.hpp>

#include <Unicorn/Utils/array_view.hpp>
#include <Unicorn/Aux/Graphics/Colors/Bgr.hpp>
#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Graphics::Colors;

using namespace Unicorn::Xr::Graphics;
using namespace Unicorn::Xr::Graphics::detail;

namespace
{
	enum class ChannelType
	{
		UInt8 = cv::DataType<uint8_t>::type,
		SInt8 = cv::DataType<int8_t>::type,
		UInt16 = cv::DataType<uint16_t>::type,
		SInt16 = cv::DataType<int16_t>::type,
		Float32 = cv::DataType<float>::type,
		Float64 = cv::DataType<double>::type,
	};

	struct MatType
	{
		enum ChannelType ChannelType;
		unsigned int ChannelCount;

		explicit MatType(int cvMatType) :
			ChannelType((enum ChannelType)(CV_MAT_DEPTH(cvMatType))),
			ChannelCount(CV_MAT_CN(cvMatType))
		{
		}

		explicit operator int() const
		{
			return CV_MAKETYPE(int(ChannelType), ChannelCount);
		}
	};

	bool GetIsChannelCountValid(OpencvPicture::Colorspace colorspace, unsigned int channelCount)
	{
		switch (colorspace)
		{
			case OpencvPicture::Colorspace::BGR:
			case OpencvPicture::Colorspace::RGB:
				return channelCount == 3;
			case OpencvPicture::Colorspace::BGRA:
			case OpencvPicture::Colorspace::RGBA:
				return channelCount == 4;
			default:
				throw logic_error("Invalid Enum Value");
		}
	}

	template <OpencvPicture::Colorspace Colorspace, typename T>
	struct Colorspace_;

	template <typename T>
	struct Colorspace_<OpencvPicture::Colorspace::BGR, T>
	{
		using type = Bgr<T>;
	};

	template <typename T>
	struct Colorspace_<OpencvPicture::Colorspace::BGRA, T>
	{
		using type = Bgra<T>;
	};

	template <typename T>
	struct Colorspace_<OpencvPicture::Colorspace::RGB, T>
	{
		using type = Rgb<T>;
	};

	template <typename T>
	struct Colorspace_<OpencvPicture::Colorspace::RGBA, T>
	{
		using type = Rgba<T>;
	};

	template <OpencvPicture::Colorspace Colorspace, typename T>
	using Colorspace_t = typename Colorspace_<Colorspace, T>::type;
}

struct OpencvPicture::matrix_by_ref_tag
{
	constexpr matrix_by_ref_tag() = default;
};

OpencvPicture::OpencvPicture(const utf8 &uri) :
	OpencvPicture(cv::imread(uri), Metadata(), matrix_by_ref_tag())
{
}

OpencvPicture::OpencvPicture(const utf8 &uri, Density defaultPixelDensity) :
	OpencvPicture(cv::imread(uri), Metadata(defaultPixelDensity), matrix_by_ref_tag())
{
}

OpencvPicture::OpencvPicture(const cv::Mat &matrix, const Metadata &metadata) :
	OpencvPicture(matrix.clone(), metadata, matrix_by_ref_tag())
{
}

OpencvPicture::OpencvPicture(const cv::Mat &matrix, const Metadata &metadata, const matrix_by_ref_tag &tag) :
	mMatrix(matrix),
	mMetadata(metadata)
{
	if (!GetIsChannelCountValid(mMetadata.Colorspace, matrix.channels()))
		throw invalid_argument("Colorspace channel count and matrix channel count are not equal.");
}

shared_ptr<RasterPicture> OpencvPicture::Rasterize(Density minimumPixelDensity) const
{
	const auto currentPixelDensityOpt = GetPixelDensity();

	if (!currentPixelDensityOpt)
		throw logic_error("Pictures with no set pixel density can't be rasterized to a target minimumPixelDensity.");

	const auto &currentPixelDensity = *currentPixelDensityOpt;

	if
	(
		min(X(currentPixelDensity), Y(currentPixelDensity)) < minimumPixelDensity
	)
	{
		double scaleFactor = minimumPixelDensity/min(X(currentPixelDensity), Y(currentPixelDensity));

		// TODO: Find out if this scaling code always crashes.
		cv::Mat outMatrix;
		cv::resize(mMatrix, outMatrix, cv::Size(), scaleFactor, scaleFactor, cv::INTER_NEAREST);
		return make_shared<OpencvPicture>(move(outMatrix), mMetadata, matrix_by_ref_tag());
	}
	else
		return make_shared<OpencvPicture>(mMatrix, mMetadata);
}

optional<vec<OpencvPicture::Density, 2>> OpencvPicture::GetPixelDensity() const
{
	return mMetadata.PixelDensity;
}

vec<size_t, 2> OpencvPicture::GetResolution() const
{
	return { size_t(mMatrix.cols), size_t(mMatrix.rows) };
}

shared_ptr<const IccProfile> OpencvPicture::GetIccProfile() const
{
	return mMetadata.IccProfile;
}

shared_ptr<const IccProfile> OpencvPicture::GetEffectiveIccProfile() const
{
	if (auto iccProfile = GetIccProfile())
		return iccProfile;
	else
		return IccProfile::GetSrgbProfile();
}

#include <typeinfo>

namespace
{
	template <typename MatrixColor, typename BufferColor>
	void FillBuffer(const cv::Mat &mat, BufferColor (&buffer)[], const shared_ptr<const IccProfile> &profile, OpencvPicture::GamutTarget gamutTarget)
	{
		IccTransform<MatrixColor, BufferColor> transform
			(*profile, gamutTarget.IccProfile, gamutTarget.RenderingIntent);

		const auto width = mat.cols;
		const auto height = mat.rows;

		const auto scanlines =
			mat.isContinuous() ? 1 : height;

		const auto scanlineWidth =
			mat.isContinuous() ? width*height : width;

		for (size_t s = 0; s < scanlines; ++s)
		{
			const auto scanline =
				reinterpret_cast<const MatrixColor(*)[]>
				(
					mat.ptr<typename MatrixColor::channel_type>(s)
				);

			transform
			(
				*scanline,
				*reinterpret_cast<BufferColor(*)[]>(&buffer[s * scanlineWidth]),
				scanlineWidth
			);
		}
	}

	template <typename MatrixColor>
	void FillBuffer(const cv::Mat &mat, Colora (&buffer)[], const shared_ptr<const IccProfile> &profile)
	{
		const auto converter = profile->GetConverterToColor<MatrixColor, Colora>();

		const auto width = mat.cols;
		const auto height = mat.rows;

		const auto scanlines =
			mat.isContinuous() ? 1 : height;

		const auto scanlineWidth =
			mat.isContinuous() ? width*height : width;

		for (size_t s = 0; s < scanlines; ++s)
		{
			const auto scanline =
				reinterpret_cast<const MatrixColor(*)[]>
				(
					mat.ptr<typename MatrixColor::channel_type>(s)
				);

			converter
			(
				*scanline,
				*reinterpret_cast<Colora(*)[]>(&buffer[s * scanlineWidth]),
				scanlineWidth
			);

			/*
			for (size_t i = 0; i < scanlineWidth; ++i)
			{
				const auto pixelM = (*scanline)[i];
				const auto pixelB = buffer[i];

				if constexpr (is_same_v<remove_cv_t<decltype(pixelM)>, Bgr<uint8_t>>)
				{
					cout
						<< "("
						<< "dR=" << 255*pixelB.Red - int(pixelM.R) << ", "
						<< "dG=" << 255*pixelB.Green - int(pixelM.G) << ", "
						<< "dB=" << 255*pixelB.Blue - int(pixelM.B)
						<< ")"
						<< endl;
				}
				else
				{
					cout << "Not BGR!" << endl;
				}
			}

			terminate();
			*/
		}
	}

	template <OpencvPicture::Colorspace Colorspace, typename BufferColor, typename... Args>
	void FillBufferX(const cv::Mat &mat, BufferColor (&buffer)[], const ChannelType channelType, Args&&... args)
	{
		switch (channelType)
		{
			case ChannelType::UInt8:
				FillBuffer<Colorspace_t<Colorspace, uint8_t>>(mat, buffer, args...);
				return;
			case ChannelType::UInt16:
				FillBuffer<Colorspace_t<Colorspace, uint16_t>>(mat, buffer, args...);
				return;
			/*
			case ChannelType::SInt8:
				FillBuffer<Colorspace_t<Colorspace, int8_t>>(mat, buffer, args...);
				return;
			case ChannelType::SInt16:
				FillBuffer<Colorspace_t<Colorspace, int16_t>>(mat, buffer, args...);
				return;
			*/
			case ChannelType::Float32:
				FillBuffer<Colorspace_t<Colorspace, float>>(mat, buffer, args...);
				return;
			/*
			case ChannelType::Float64:
				FillBuffer<Colorspace_t<Colorspace, double>>(mat, buffer, args...);
				return;
			*/
			case ChannelType::SInt8:
			case ChannelType::SInt16:
			case ChannelType::Float64:
				throw logic_error("Internal Unicorn Error: si8, si16, and f64 color channels not yet supported.");
				return;
		}

		throw logic_error("Invalid Enum Value");
	}
}

void OpencvPicture::FillBuffer(Colora (&buffer)[]) const
{
	const auto profile = GetEffectiveIccProfile();

	const auto channelType = MatType(mMatrix.type()).ChannelType;

	switch (mMetadata.Colorspace)
	{
		case Colorspace::BGR:
			FillBufferX<Colorspace::BGR>(mMatrix, buffer, channelType, profile);
			break;
		case Colorspace::BGRA:
			FillBufferX<Colorspace::BGRA>(mMatrix, buffer, channelType, profile);
			break;
		case Colorspace::RGB:
			FillBufferX<Colorspace::RGB>(mMatrix, buffer, channelType, profile);
			break;
		case Colorspace::RGBA:
			FillBufferX<Colorspace::RGBA>(mMatrix, buffer, channelType, profile);
			break;
	}
}

template <typename T>
void OpencvPicture::FillBufferImpl(GamutTarget gamutTarget, T (&buffer)[]) const
{
	const auto profile = GetEffectiveIccProfile();

	const auto channelType = MatType(mMatrix.type()).ChannelType;

	switch (mMetadata.Colorspace)
	{
		case Colorspace::BGR:
			FillBufferX<Colorspace::BGR>(mMatrix, buffer, channelType, profile, gamutTarget);
			break;
		case Colorspace::BGRA:
			FillBufferX<Colorspace::BGRA>(mMatrix, buffer, channelType, profile, gamutTarget);
			break;
		case Colorspace::RGB:
			FillBufferX<Colorspace::RGB>(mMatrix, buffer, channelType, profile, gamutTarget);
			break;
		case Colorspace::RGBA:
			FillBufferX<Colorspace::RGBA>(mMatrix, buffer, channelType, profile, gamutTarget);
			break;
	}
}

void OpencvPicture::FillBuffer(GamutTarget gamutTarget, Rgba<uint8_t> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void OpencvPicture::FillBuffer(GamutTarget gamutTarget, Rgba<uint16_t> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void OpencvPicture::FillBuffer(GamutTarget gamutTarget, Rgba<float> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void OpencvPicture::FillBuffer(GamutTarget gamutTarget, Rgb<uint8_t> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void OpencvPicture::FillBuffer(GamutTarget gamutTarget, Rgb<uint16_t> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}

void OpencvPicture::FillBuffer(GamutTarget gamutTarget, Rgb<float> (&buffer)[]) const
{
	FillBufferImpl(gamutTarget, buffer);
}
