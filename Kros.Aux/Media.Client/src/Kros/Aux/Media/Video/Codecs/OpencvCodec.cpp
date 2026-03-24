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

#include "OpencvCodec.hpp"

#include <algorithm>
#include <opencv2/core/ocl.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include "Kros/Aux/Media/Video/IntraframeFormat.hpp"
#include "Kros/Aux/Media/Video/OpencvInterop.hpp"
#include "Kros/Aux/Media/Video/MacropixelImageEncoding.hpp"

#include "detail/OpencvConversionCodes.hpp"

using namespace std;
using namespace cv;

using namespace Kros::Utils;

using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Video;
using namespace Kros::Aux::Media::Video::detail;
using namespace Kros::Aux::Media::Video::Codecs;
using namespace Kros::Aux::Media::Video::Codecs::detail;

poly_flyweight<StreamFormat> OpencvCodec::GetConvertedFormat(const poly_flyweight<StreamFormat> &inputFormat) const
{
	if (const auto inputFormatIf = dynamic_cast<const Video::IntraframeFormat *>(&(inputFormat.get())))
		return Video::IntraframeFormat(GetConvertedFormat(inputFormatIf->GetFrameFormat()));
	else
		throw invalid_argument("Input stream format not supported by this codec.");
}

poly_flyweight<Frame::Format> OpencvCodec::GetConvertedFormat(const poly_flyweight<Frame::Format> &inputFormat) const
{
	const Frame::Format& inputFrameFormat = inputFormat;
	const ImageFormat& inputImageFormat = inputFrameFormat.GetImageFormat();
	const auto inputImageEncoding = inputImageFormat.GetEncoding();

	if
	(
		(
			TryGetOpencvConversionCode(inputImageEncoding, mOutputEncoding) or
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
					inputImageFormat.GetColorspace(),
					inputImageFormat.GetAlphaBlending()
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

void OpencvCodec::Convert(Frame&& in, Frame& out)
{
	const auto imageCount = in.GetImages().size();

	for (size_t imageIndex = 0; imageIndex < imageCount; ++imageIndex)
	{
		auto& inImage = in.GetImage(imageIndex);
		const auto inEncoding = inImage.GetFormat().get().GetEncoding();
		auto& outImage = out.GetImage(imageIndex);
		
		switch (inEncoding)
		{
			case ImageEncoding::Mjpeg:
				if (mOutputEncoding == ImageEncoding::B8G8R8)
					ConvertMjpeg(move(inImage), outImage);
				else
					throw invalid_argument("Input image encoding not supported by this codec.");
				break;
			default:
			{
				if (inEncoding == mOutputEncoding)
					throw logic_error("Internal Kros Error: OpenCV codec implementation does not support no-op conversions.");

				const auto opencvConversionCode = TryGetOpencvConversionCode(inEncoding, mOutputEncoding);

				if (!opencvConversionCode)
					throw invalid_argument("Input frame format not supported by this codec.");

				Convert(move(inImage), outImage, *opencvConversionCode);
			}
				break;
		}
	}
}

void OpencvCodec::Convert(Image&& in, Image& out, int ocvConversionCode)
{
	//const auto &inPlane = in.GetPlane(0);
	//const auto inResolution = in.GetFormat().GetResolution();
	const ImageFormat& outFormat = out.GetFormat();
	const auto outEncoding = MacropixelImageEncodingInfo::TryGet(outFormat.GetEncoding()).value();

	if (outFormat.GetPixelCount() % outEncoding.GetMacropixelPixelCount() != 0)
		throw std::logic_error("Internal Kros Error: Partial macropixels not supported.");

	const size_t outDataSize =
		outEncoding.GetMacropixelDataSize() * outFormat.GetPixelCount() / outEncoding.GetMacropixelPixelCount();

	auto &outPlaneBuffer = out.GetPlane(0).Buffer;

	outPlaneBuffer = mBufferPool.Allocate(outDataSize);

	//Mat inMat(Y(inResolution), X(inResolution), CV_8UC3, (uint8_t *)(inPlane.Buffer.data()), Mat::AUTO_STEP);
	//Mat outMat(Y(outResolution), X(outResolution), CV_8UC3, (uint8_t *)(outPlaneBuffer.data()), Mat::AUTO_STEP);

	cv::ocl::setUseOpenCL(true);
	if (!cv::ocl::useOpenCL())
		throw runtime_error("Failed to use OpenCV w/ OpenCL.");

	auto inMat = ToOpencvInputArray(move(in), 0);
	auto outMat = ToOpencvMat(out, 0);

	cvtColor(inMat, outMat, ocvConversionCode);
}

void OpencvCodec::ConvertMjpeg(Image&& in, Image& out)
{
	const auto &inPlane = in.GetPlane(0);
	const auto outResolution = out.GetFormat().get().GetResolution();
	const size_t outDataSize = 3 * X(outResolution)*Y(outResolution);
	auto &outPlaneBuffer = out.GetPlane(0).Buffer;

	outPlaneBuffer = mBufferPool.Allocate(outDataSize);

	Mat mat(Y(outResolution), X(outResolution), CV_8UC3, (uint8_t *)(outPlaneBuffer.data()), Mat::AUTO_STEP);

	cv::ocl::setUseOpenCL(true);
	if (!cv::ocl::useOpenCL())
		throw runtime_error("Failed to use OpenCV w/ OpenCL.");

	imdecode(_InputArray((const uint8_t *)(inPlane.Buffer.data()), inPlane.Buffer.size()), ImreadModes::IMREAD_COLOR, &mat);
}
