#include "OpencvCodec.hpp"

#include <algorithm>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include "Kros/Aux/Media/Video/IntraframeFormat.hpp"
#include "Kros/Aux/Media/Video/OpencvInterop.hpp"
#include "Kros/Aux/Media/Video/MacropixelImageEncoding.hpp"

using namespace std;
using namespace cv;

using namespace Kros::Utils;

using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Video;
using namespace Kros::Aux::Media::Video::detail;
using namespace Kros::Aux::Media::Video::Codecs;

poly_flyweight<StreamFormat> OpencvCodec::GetConvertedFormat(const poly_flyweight<StreamFormat> &inputFormat) const
{
	if (const auto inputFormatIf = dynamic_cast<const Video::IntraframeFormat *>(&(inputFormat.get())))
		return Video::IntraframeFormat(GetConvertedFormat(inputFormatIf->GetFrameFormat()));
	else
		throw invalid_argument("Input stream format not supported by this codec.");
}

poly_flyweight<Frame::Format> OpencvCodec::GetConvertedFormat(const poly_flyweight<Frame::Format> &inputFormat) const
{
	const auto &inputFrameFormat = inputFormat.get();
	const auto &inputImageFormat = inputFrameFormat.GetImageFormat();
	const auto inputImageEncoding = inputImageFormat.GetEncoding();

	if
	(
		(
			inputImageEncoding == Video::ImageEncoding::R8G8B8 or
			inputImageEncoding == Video::ImageEncoding::B8G8R8 or
			inputImageEncoding == Video::ImageEncoding::UYVY or
			inputImageEncoding == Video::ImageEncoding::YUYV or
			(inputImageEncoding == Video::ImageEncoding::Mjpeg and mOutputEncoding == Video::ImageEncoding::B8G8R8)
		) and
		(inputImageFormat.GetPlanes().size() == 1)
	)
	{
		return
			Video::Frame::Format
			(
				inputFrameFormat.GetStereoFormat(),
				Video::ImageFormat::GetFormat
				(
					mOutputEncoding,
					inputImageFormat.GetResolution(),
					inputImageFormat.GetColorspace()
				)
			);
	}
	else
		throw invalid_argument("Input frame format not supported by this codec.");
}

OpencvCodec::OpencvCodec(ImageEncoding outputEncoding) :
	mOutputEncoding(outputEncoding)
{
}

namespace
{
	int GetOpencvConversionCode(ImageEncoding inEncoding, ImageEncoding outEncoding)
	{
		switch (inEncoding)
		{
			case ImageEncoding::B8G8R8:
				switch (outEncoding)
				{
					case ImageEncoding::B8G8R8:
						throw logic_error("Internal Kros Error: OpenCV codec implementation does not support no-op conversions.");
						break;
					case ImageEncoding::R8G8B8:
						return COLOR_BGR2RGB;
						break;
					case ImageEncoding::UYVY:
						throw logic_error("Internal Kros Error: OpenCV codec implementation does not support this conversion.");
						break;
					case ImageEncoding::YUYV:
						throw logic_error("Internal Kros Error: OpenCV codec implementation does not support this conversion.");
						break;
					default:
						throw logic_error("Internal Kros Error: OpenCV codec implementation does not support this conversion.");
				}
				break;
			case ImageEncoding::R8G8B8:
				switch (outEncoding)
				{
					case ImageEncoding::B8G8R8:
						return COLOR_RGB2BGR;
						break;
					case ImageEncoding::R8G8B8:
						throw logic_error("Internal Kros Error: OpenCV codec implementation does not support no-op conversions.");
						break;
					case ImageEncoding::UYVY:
						throw logic_error("Internal Kros Error: OpenCV codec implementation does not support this conversion.");
						break;
					case ImageEncoding::YUYV:
						throw logic_error("Internal Kros Error: OpenCV codec implementation does not support this conversion.");
						break;
					default:
						throw logic_error("Internal Kros Error: OpenCV codec implementation does not support this conversion.");
				}
				break;
			case ImageEncoding::UYVY:
				switch (outEncoding)
				{
					case ImageEncoding::B8G8R8:
						return COLOR_YUV2BGR_UYVY;
						break;
					case ImageEncoding::R8G8B8:
						return COLOR_YUV2RGB_UYVY;
						break;
					case ImageEncoding::UYVY:
						throw logic_error("Internal Kros Error: OpenCV codec implementation does not support no-op conversions.");
						break;
					case ImageEncoding::YUYV:
						throw logic_error("Internal Kros Error: OpenCV codec implementation does not support this conversion.");
						break;
					default:
						throw logic_error("Internal Kros Error: OpenCV codec implementation does not support this conversion.");
				}
				break;
			case ImageEncoding::YUYV:
				switch (outEncoding)
				{
					case ImageEncoding::B8G8R8:
						return COLOR_YUV2BGR_YUYV;
						break;
					case ImageEncoding::R8G8B8:
						return COLOR_YUV2RGB_YUYV;
						break;
					case ImageEncoding::UYVY:
						throw logic_error("Internal Kros Error: OpenCV codec implementation does not support this conversion.");
						break;
					case ImageEncoding::YUYV:
						throw logic_error("Internal Kros Error: OpenCV codec implementation does not support no-op conversions.");
						break;
					default:
						throw logic_error("Internal Kros Error: OpenCV codec implementation does not support this conversion.");
				}
				break;
			default:
				throw logic_error("Internal Kros Error: OpenCV codec implementation does not support this conversion.");
		}
	}
}

void OpencvCodec::Convert(Frame &&in, Frame &out)
{
	const auto imageCount = in.GetImages().size();

	for (size_t imageIndex = 0; imageIndex < imageCount; ++imageIndex)
	{
		auto &inImage = in.GetImage(imageIndex);
		const auto inEncoding = inImage.GetFormat().GetEncoding();
		auto &outImage = out.GetImage(imageIndex);
		
		switch (inEncoding)
		{
			case ImageEncoding::R8G8B8:
				Convert(move(inImage), outImage, COLOR_RGB2BGR);
				break;
			case ImageEncoding::UYVY:
				Convert(move(inImage), outImage, COLOR_YUV2BGR_UYVY);
				break;
			case ImageEncoding::YUYV:
				Convert(move(inImage), outImage, COLOR_YUV2BGR_YUYV);
				break;
			case ImageEncoding::Mjpeg:
				if (mOutputEncoding == ImageEncoding::B8G8R8)
					ConvertMjpeg(move(inImage), outImage);
				else
					throw invalid_argument("Input image encoding not supported by this codec.");
				break;
			default:
				Convert(move(inImage), outImage, GetOpencvConversionCode(inEncoding, mOutputEncoding));
				break;
		}
	}
}

void OpencvCodec::Convert(Image &&in, Image &out, int ocvConversionCode)
{
	//const auto &inPlane = in.GetPlane(0);
	//const auto inResolution = in.GetFormat().GetResolution();
	const auto &outFormat = out.GetFormat();
	const auto outEncoding = MacropixelImageEncodingInfo::TryGet(outFormat.GetEncoding()).value();

	if (outFormat.GetPixelCount() % outEncoding.GetMacropixelPixelCount() != 0)
		throw std::logic_error("Internal Kros Error: Partial macropixels not supported.");

	const size_t outDataSize =
		outEncoding.GetMacropixelDataSize() * outFormat.GetPixelCount() / outEncoding.GetMacropixelPixelCount();

	auto &outPlaneBuffer = out.GetPlane(0).Buffer;

	outPlaneBuffer = mBufferPool.Allocate(outDataSize);

	//Mat inMat(Y(inResolution), X(inResolution), CV_8UC3, (uint8_t *)(inPlane.Buffer.data()), Mat::AUTO_STEP);
	//Mat outMat(Y(outResolution), X(outResolution), CV_8UC3, (uint8_t *)(outPlaneBuffer.data()), Mat::AUTO_STEP);

	cvtColor(ToOpencvMat(move(in), 0), ToOpencvMat(out, 0), ocvConversionCode);
}

void OpencvCodec::ConvertMjpeg(Image &&in, Image &out)
{
	const auto &inPlane = in.GetPlane(0);
	const auto outResolution = out.GetFormat().GetResolution();
	const size_t outDataSize = 3 * X(outResolution)*Y(outResolution);
	auto &outPlaneBuffer = out.GetPlane(0).Buffer;

	outPlaneBuffer = mBufferPool.Allocate(outDataSize);

	Mat mat(Y(outResolution), X(outResolution), CV_8UC3, (uint8_t *)(outPlaneBuffer.data()), Mat::AUTO_STEP);
	imdecode(_InputArray((const uint8_t *)(inPlane.Buffer.data()), inPlane.Buffer.size()), ImreadModes::IMREAD_COLOR, &mat);
}
