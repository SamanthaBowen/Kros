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

Subimage Frame::GetSubimage(StereoChannel channel)
{
	const auto &stereoFormat = mFormat.get().GetStereoFormat();
	
	return MakeSubimage(mImages[stereoFormat.GetImageIndex(channel)], stereoFormat.GetImagePixelSlice(channel));
}

ConstSubimage Frame::GetSubimage(StereoChannel channel) const
{
	const auto &stereoFormat = mFormat.get().GetStereoFormat();
	
	return MakeSubimage(mImages[stereoFormat.GetImageIndex(channel)], stereoFormat.GetImagePixelSlice(channel));
}
