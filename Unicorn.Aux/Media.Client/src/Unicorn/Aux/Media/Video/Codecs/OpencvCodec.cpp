#include "OpencvCodec.hpp"

#include <algorithm>
#include <opencv2/imgcodecs.hpp>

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

	if
	(
		(inputImageFormat.GetEncoding() == Video::ImageEncoding::Mjpeg) and
		(inputImageFormat.GetPlanes().size() == 1)
	)
	{
		return
			Video::Frame::Format
			(
				inputFrameFormat.GetStereoFormat(),
				Video::ImageFormat::GetRgbFormat
				(
					RgbImageEncoding::B8G8R8,
					inputImageFormat.GetResolution(),
					inputImageFormat.GetColorspace()
				)
			);
	}
	else
		throw invalid_argument("Input message format not supported by this codec.");
}

void OpencvCodec::ConvertImpl(Frame &&in, Frame &out)
{
	const auto imageCount = in.GetImages().size();

	for (size_t imageIndex = 0; imageIndex < imageCount; ++imageIndex)
	{
		const auto &inPlane = in.GetImage(imageIndex).GetPlane(0);
		const auto outResolution = out.GetFormat().get().GetImageFormat().GetResolution();
		const size_t outDataSize = 3 * X(outResolution)*Y(outResolution);
		auto &outPlaneBuffer = out.GetImage(imageIndex).GetPlane(0).Buffer;

		outPlaneBuffer = mBufferPool.Allocate(outDataSize);

		Mat mat(Y(outResolution), X(outResolution), CV_8UC3, (uint8_t *)(outPlaneBuffer.data()), Mat::AUTO_STEP);
		imdecode(_InputArray((const uint8_t *)(inPlane.Buffer.data()), inPlane.Buffer.size()), ImreadModes::IMREAD_COLOR, &mat);
	}
}
