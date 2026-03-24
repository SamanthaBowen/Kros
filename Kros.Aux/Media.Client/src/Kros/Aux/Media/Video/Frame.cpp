/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "Frame.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Video;

Frame::Frame(const poly_flyweight<Format> &format) :
	mFormat(format)
{
	const auto imagesCount = mFormat->GetStereoFormat().GetImageCount();
	mImages.reserve(imagesCount);

	const auto &imageFormat = format.get().GetImageFormat();

	for (size_t i = 0; i < imagesCount; ++i)
		mImages.emplace_back(imageFormat);
}

Subimage Frame::GetSubimage(StereoChannel channel)
{
	const auto& stereoFormat = mFormat->GetStereoFormat();

	return MakeSubimage(mImages[stereoFormat.GetImageIndex(channel)], stereoFormat.GetImagePixelSlice(channel));
}

ConstSubimage Frame::GetSubimage(StereoChannel channel) const
{
	const auto& stereoFormat = mFormat->GetStereoFormat();

	return MakeSubimage(mImages[stereoFormat.GetImageIndex(channel)], stereoFormat.GetImagePixelSlice(channel));
}
