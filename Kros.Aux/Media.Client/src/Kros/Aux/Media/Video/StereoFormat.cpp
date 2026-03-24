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

#include "StereoFormat.hpp"

#include <boost/qvm/vec_access.hpp>

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Video;

StereoFormat StereoFormat::GetMonoFormat(const vec<uint32_t, 2> &resolution)
{
	return
		StereoFormat
		(
			{
				ImageStereoFormat::GetMonoFormat(resolution)
			}
		);
}

StereoFormat StereoFormat::GetStereoMultiimageFormat(const vec<uint32_t, 2> &perEyeResolution)
{
	return
		StereoFormat
		(
			{
				ImageStereoFormat::GetSingleChannelFormat(StereoChannel::Left, perEyeResolution),
				ImageStereoFormat::GetSingleChannelFormat(StereoChannel::Right, perEyeResolution)
			}
		);
}

StereoFormat::StereoFormat(vector<ImageStereoFormat> imageFormats) :
	mImageFormats(move(imageFormats))
{
	for (size_t i = 0; i < mImageFormats.size(); ++i)
	{
		const auto &imageFormat = mImageFormats[i];

		for (const auto channel : imageFormat.GetChannels())
		{
			if (mImageIndexByChannel.count(channel) != 0)
				throw invalid_argument("Channels must be limited to one image.");

			mImageIndexByChannel.emplace(channel, i);
		}
	}
}

StereoFormat::StereoFormat(const vec<uint32_t, 2> &imageResolution, StereoEncoding encoding)
{
	const auto &imageEncodings = encoding.GetImageEncodings();

	for (size_t i = 0; i < imageEncodings.size(); ++i)
	{
		const auto &imageFormat = mImageFormats.emplace_back(imageResolution, imageEncodings[i]);

		for (const auto channel : imageFormat.GetChannels())
		{
			if (mImageIndexByChannel.count(channel) != 0)
				throw invalid_argument("Channels must be limited to one image.");

			mImageIndexByChannel.emplace(channel, i);
		}
	}
}
