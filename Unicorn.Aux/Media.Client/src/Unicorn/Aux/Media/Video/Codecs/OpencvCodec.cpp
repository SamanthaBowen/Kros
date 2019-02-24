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
	const auto &inputBufferFormat = inputFormat.get().GetBufferFormat();

	if
	(
		(inputBufferFormat.GetEncoding() == Video::BufferEncoding::Mjpeg) and
		(inputBufferFormat.GetPlanes().size() == 1)
	)
	{
		return
			Video::Frame::Format::GetRgbFormat
			(
				RgbBufferEncoding::B8G8R8,
				inputBufferFormat.GetResolution(),
				inputBufferFormat.GetColorspace()
			);
	}
	else
		throw invalid_argument("Input message format not supported by this codec.");
}

void OpencvCodec::ConvertImpl(const Frame &in, Frame &out) const
{
	const auto &inPlane = in.GetBuffer().GetPlane(0);
	const auto outResolution = out.GetFormat().get().GetBufferFormat().GetResolution();
	const size_t outDataSize = 3 * X(outResolution)*Y(outResolution);
	auto &outPlane = out.GetBuffer().GetPlane(0);

	outPlane.InitializeData(outDataSize);
	outPlane.SetDataSize(outDataSize);

	Mat mat(Y(outResolution), X(outResolution), CV_8UC3, (uint8_t *)(outPlane.GetData()), Mat::AUTO_STEP);
	imdecode(_InputArray((const uint8_t *)(inPlane.GetData()), inPlane.GetDataSize()), ImreadModes::IMREAD_COLOR, &mat);
}
