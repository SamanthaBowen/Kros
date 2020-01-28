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
				{ channel, slice(0, X(resolution) * Y(resolution)) }
			}
		);
}

ImageStereoFormat::ImageStereoFormat(const std::map<StereoChannel, slice> &pixelSlicesByChannel)
{
	for (const auto channelSlicePair : pixelSlicesByChannel)
		AddSlice(channelSlicePair.first, channelSlicePair.second);
}

ImageStereoFormat::ImageStereoFormat(const vec<uint32_t, 2> &imageResolution, ImageStereoEncoding encoding)
{
	switch (encoding)
	{
		case ImageStereoEncoding::WholeCenter:
			AddSlice(StereoChannel::Center, slice(0, X(imageResolution)*Y(imageResolution)));
			break;
		case ImageStereoEncoding::WholeLeft:
			AddSlice(StereoChannel::Left, slice(0, X(imageResolution)*Y(imageResolution)));
			break;
		case ImageStereoEncoding::WholeRight:
			AddSlice(StereoChannel::Right, slice(0, X(imageResolution)*Y(imageResolution)));
			break;
		case ImageStereoEncoding::SideBySideLeftRight:
			AddSlice(StereoChannel::Left, slice(0, X(imageResolution)*Y(imageResolution), X(imageResolution)/2, X(imageResolution)/2));
			AddSlice(StereoChannel::Right, slice(X(imageResolution)/2, X(imageResolution)*Y(imageResolution), X(imageResolution)/2, X(imageResolution)/2));
			break;
	}
}

void ImageStereoFormat::AddSlice(StereoChannel channel, const slice &slice)
{
	mChannels.insert(channel);
	mSlices.push_back(slice);
}
