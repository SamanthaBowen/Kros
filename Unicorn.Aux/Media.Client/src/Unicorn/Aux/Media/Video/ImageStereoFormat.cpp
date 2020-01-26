#include "ImageStereoFormat.hpp"

#include <boost/qvm/vec_access.hpp>

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

ImageStereoFormat ImageStereoFormat::GetSingleChannelFormat(StereoChannel channel, const vec<uint32_t, 2> &resolution)
{
	return
		ImageStereoFormat
		(
			{
				{ channel, ImageSlice(0, X(resolution) * Y(resolution)) }
			}
		);
}

ImageStereoFormat::ImageStereoFormat(const std::map<StereoChannel, ImageSlice> &slicesByChannel)
{
	for (const auto channelSlicePair : slicesByChannel)
		AddSlice(channelSlicePair.first, channelSlicePair.second);
}

ImageStereoFormat::ImageStereoFormat(const boost::qvm::vec<uint32_t, 2> &imageResolution, ImageStereoEncoding encoding)
{
	switch (encoding)
	{
		case ImageStereoEncoding::WholeCenter:
			AddSlice(StereoChannel::Center, ImageSlice(0, X(imageResolution)*Y(imageResolution)));
			break;
		case ImageStereoEncoding::WholeLeft:
			AddSlice(StereoChannel::Left, ImageSlice(0, X(imageResolution)*Y(imageResolution)));
			break;
		case ImageStereoEncoding::WholeRight:
			AddSlice(StereoChannel::Right, ImageSlice(0, X(imageResolution)*Y(imageResolution)));
			break;
		case ImageStereoEncoding::SideBySideLeftRight:
			AddSlice(StereoChannel::Left, ImageSlice::GetBox(0, 0, X(imageResolution)/2, Y(imageResolution), X(imageResolution)));
			AddSlice(StereoChannel::Right, ImageSlice::GetBox(X(imageResolution)/2, 0, X(imageResolution)/2, Y(imageResolution), X(imageResolution)));
			break;
	}
}

void ImageStereoFormat::AddSlice(StereoChannel channel, const ImageSlice &slice)
{
	mChannels.insert(channel);
	mSlices.push_back(slice);
}
