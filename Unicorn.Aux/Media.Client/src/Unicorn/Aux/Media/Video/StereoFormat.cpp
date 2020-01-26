#include "StereoFormat.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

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
	for (const auto &imageEncoding : encoding.GetImageEncodings())
		mImageFormats.emplace_back(imageResolution, imageEncoding);
	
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
