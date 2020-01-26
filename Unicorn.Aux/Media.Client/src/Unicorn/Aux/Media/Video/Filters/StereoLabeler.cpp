#include "StereoLabeler.hpp"

#include "Unicorn/Aux/Media/Video/IntraframeFormat.hpp"

using namespace std;

using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;
using namespace Unicorn::Aux::Media::Video::Filters;

StereoLabeler::StereoLabeler(StereoEncoding encoding) :
	mEncoding(encoding)
{
}

poly_flyweight<StreamFormat> StereoLabeler::GetConvertedFormat(const poly_flyweight<StreamFormat> &inputFormat) const
{
	if (const auto inputFormatIf = dynamic_cast<const Video::IntraframeFormat *>(&(inputFormat.get())))
		return Video::IntraframeFormat(GetConvertedFormat(inputFormatIf->GetFrameFormat()));
	else
		throw invalid_argument("Input stream format not supported by this codec.");
}

poly_flyweight<Frame::Format> StereoLabeler::GetConvertedFormat(const poly_flyweight<Frame::Format> &inputFormat) const
{
	const auto &inputFrameFormat = inputFormat.get();
	const auto &inputImageFormat = inputFrameFormat.GetImageFormat();

	if (inputFrameFormat.GetStereoFormat().GetImageCount() == mEncoding.GetImageCount())
		return Video::Frame::Format(StereoFormat(inputImageFormat.GetResolution(), mEncoding), inputImageFormat);
	else
		throw invalid_argument("Input message format not supported by this codec.");
}

void StereoLabeler::ConvertImpl(Frame &&in, Frame &out)
{
	const auto imageCount = in.GetImages().size();

	for (size_t imageIndex = 0; imageIndex < imageCount; ++imageIndex)
		swap(in.GetImage(imageIndex), out.GetImage(imageIndex));
}
