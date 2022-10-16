#include "StereoLabeler.hpp"

#include "Kros/Aux/Media/Video/IntraframeFormat.hpp"

using namespace std;

using namespace Kros::Utils;

using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Video;
using namespace Kros::Aux::Media::Video::Filters;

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
	const Frame::Format& inputFrameFormat = inputFormat;
	const auto& inputImageFormat = inputFrameFormat.GetImageFormat();

	if (inputFrameFormat.GetStereoFormat().GetImageCount() == mEncoding.GetImageCount())
		return Video::Frame::Format(StereoFormat(inputImageFormat.get().GetResolution(), mEncoding), inputImageFormat);
	else
		throw invalid_argument("Input frame format not supported by this codec.");
}

void StereoLabeler::Convert(Frame &&in, Frame &out)
{
	const auto imageCount = in.GetImages().size();

	for (size_t imageIndex = 0; imageIndex < imageCount; ++imageIndex)
		swap(in.GetImage(imageIndex), out.GetImage(imageIndex));
}
