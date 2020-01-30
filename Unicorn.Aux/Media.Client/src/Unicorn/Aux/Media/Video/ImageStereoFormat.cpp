#include "ImageStereoFormat.hpp"

#include <boost/qvm/vec_access.hpp>

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

ImageStereoFormat ImageStereoFormat::GetSingleChannelFormat(StereoChannel channel, const vec<uint32_t, 2> &resolution)
{
	switch (channel)
	{
		case StereoChannel::Center:
			return ImageStereoFormat(resolution, ImageStereoEncoding::WholeCenter);
		case StereoChannel::Left:
			return ImageStereoFormat(resolution, ImageStereoEncoding::WholeLeft);
		case StereoChannel::Right:
			return ImageStereoFormat(resolution, ImageStereoEncoding::WholeRight);
	}
}

ImageStereoFormat::ImageStereoFormat(const vec<uint32_t, 2> &imageResolution, ImageStereoEncoding encoding)
{
	switch (encoding)
	{
		case ImageStereoEncoding::WholeCenter:
			AddChannel
			(
				StereoChannel::Center,
				slice(0, X(imageResolution)*Y(imageResolution)),
				imageResolution
			);
			break;
		case ImageStereoEncoding::WholeLeft:
			AddChannel
			(
				StereoChannel::Left,
				slice(0, X(imageResolution)*Y(imageResolution)),
				imageResolution
			);
			break;
		case ImageStereoEncoding::WholeRight:
			AddChannel
			(
				StereoChannel::Right,
				slice(0, X(imageResolution)*Y(imageResolution)),
				imageResolution
			);
			break;
		case ImageStereoEncoding::SideBySideLeftRight:
			AddChannel
			(
				StereoChannel::Left,
				slice(0, X(imageResolution)*Y(imageResolution), X(imageResolution)/2, X(imageResolution)/2),
				{ X(imageResolution)/2, Y(imageResolution) }
			);
			AddChannel
			(
				StereoChannel::Right,
				slice(X(imageResolution)/2, X(imageResolution)*Y(imageResolution), X(imageResolution)/2, X(imageResolution)/2),
				{ X(imageResolution)/2, Y(imageResolution) }
			);
			break;
	}
}

void ImageStereoFormat::AddChannel(StereoChannel channel, const slice &slice, const boost::qvm::vec<size_t, 2> &resolution)
{
	mChannels.insert(channel);
	mSlices.push_back(slice);
	mResolutions.push_back(resolution);
}
