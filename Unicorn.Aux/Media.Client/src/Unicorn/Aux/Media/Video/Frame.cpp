#include "Frame.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

Frame::Frame(const poly_flyweight<Format> &format) :
	mFormat(format)
{
	const auto &stereoChannels = mFormat.get().GetStereoFormat().GetChannels();
	mImages.reserve(stereoChannels.size());

	const auto &imageFormat = format.get().GetImageFormat();

	for (const auto channel : stereoChannels)
		mImages.emplace_back(imageFormat);
}

Image &Frame::GetImage(StereoChannel channel)
{
	const auto &stereoChannels = mFormat.get().GetStereoFormat().GetChannels();

	return mImages.at(distance(stereoChannels.begin(), stereoChannels.find(channel)));
}

const Image &Frame::GetImage(StereoChannel channel) const
{
	const auto &stereoChannels = mFormat.get().GetStereoFormat().GetChannels();

	return mImages.at(distance(stereoChannels.begin(), stereoChannels.find(channel)));
}
