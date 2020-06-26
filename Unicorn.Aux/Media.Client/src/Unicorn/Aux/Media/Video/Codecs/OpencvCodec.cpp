#include "OpencvCodec.hpp"

#include <algorithm>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include "Unicorn/Aux/Media/Video/IntraframeFormat.hpp"

using namespace std;
using namespace cv;

using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;
using namespace Unicorn::Aux::Media::Video::Codecs;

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
			inputImageEncoding == Video::ImageEncoding::UYVY or
			inputImageEncoding == Video::ImageEncoding::YUYV or
			inputImageEncoding == Video::ImageEncoding::Mjpeg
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
					ImageEncoding::B8G8R8,
					inputImageFormat.GetResolution(),
					inputImageFormat.GetColorspace()
				)
			);
	}
	else
		throw invalid_argument("Input frame format not supported by this codec.");
}

void OpencvCodec::ConvertImpl(Frame &&in, Frame &out)
{
	const auto imageCount = in.GetImages().size();

	for (size_t imageIndex = 0; imageIndex < imageCount; ++imageIndex)
	{
		auto &inImage = in.GetImage(imageIndex);
		auto &outImage = out.GetImage(imageIndex);
		
		switch (inImage.GetFormat().GetEncoding())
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
				ConvertMjpeg(move(inImage), outImage);
				break;
			default:
				throw invalid_argument("Input image encoding not supported by this codec.");
		}
	}
}

void OpencvCodec::Convert(Image &&in, Image &out, int ocvConversionCode)
{
	// NOTE: This only converts correctly to encodings with 3 bytes per pixel.

	const auto &inPlane = in.GetPlane(0);
	const auto inResolution = in.GetFormat().GetResolution();
	const auto outResolution = out.GetFormat().GetResolution();
	const size_t outDataSize = 3 * X(outResolution)*Y(outResolution);
	auto &outPlaneBuffer = out.GetPlane(0).Buffer;

	outPlaneBuffer = mBufferPool.Allocate(outDataSize);

	Mat inMat(Y(inResolution), X(inResolution), CV_8UC2, (uint8_t *)(inPlane.Buffer.data()), Mat::AUTO_STEP);
	Mat outMat(Y(outResolution), X(outResolution), CV_8UC3, (uint8_t *)(outPlaneBuffer.data()), Mat::AUTO_STEP);

	cvtColor(inMat, outMat, ocvConversionCode);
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
