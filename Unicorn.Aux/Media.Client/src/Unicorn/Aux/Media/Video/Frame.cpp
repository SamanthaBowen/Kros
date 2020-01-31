#include "Frame.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

Frame::Frame(const poly_flyweight<Format> &format) :
	mFormat(format)
{
	const auto imagesCount = mFormat.get().GetStereoFormat().GetImageCount();
	mImages.reserve(imagesCount);

	const auto &imageFormat = format.get().GetImageFormat();

	for (size_t i = 0; i < imagesCount; ++i)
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
