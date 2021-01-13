#ifndef Unicorn_Aux_Media_Video_ImageStereoFormat_hpp
#define Unicorn_Aux_Media_Video_ImageStereoFormat_hpp

#include <map>
#include <vector>
#include <boost/qvm/vec.hpp>
#include <Unicorn/Utils/enum_set.hpp>
#include <Unicorn/Utils/Slicing/slice.hpp>

#include "StereoChannel.hpp"
#include "ImageStereoEncoding.hpp"

namespace Unicorn::Aux::Media::Video
{
	//! \brief Mappings from image slices to subimages for each stereo channel.
	class ImageStereoFormat
	{
		public:
			static ImageStereoFormat GetMonoFormat(const boost::qvm::vec<uint32_t, 2> &resolution);
			static ImageStereoFormat GetSingleChannelFormat(StereoChannel channel, const boost::qvm::vec<uint32_t, 2> &resolution);

			ImageStereoFormat(const boost::qvm::vec<uint32_t, 2> &imageResolution, ImageStereoEncoding encoding);

			constexpr bool operator ==(const ImageStereoFormat &rhs) const;
			constexpr bool operator !=(const ImageStereoFormat &rhs) const;
			size_t hash_code() const;
			
			const Utils::enum_set<StereoChannel> &GetChannels() const;
			const Utils::slice &GetPixelSlice(StereoChannel channel) const;
			boost::qvm::vec<size_t, 2> GetResolution(StereoChannel channel) const;
		private:
			Utils::enum_set<StereoChannel> mChannels;
			std::vector<Utils::slice> mSlices;
			std::vector<boost::qvm::vec<size_t, 2>> mResolutions;
			
			void AddChannel(StereoChannel channel, const Utils::slice &slice, const boost::qvm::vec<size_t, 2> &resolution);
	};

	inline ImageStereoFormat ImageStereoFormat::GetMonoFormat(const boost::qvm::vec<uint32_t, 2> &resolution)
	{
		return GetSingleChannelFormat(StereoChannel::Center, resolution);
	}

	inline constexpr bool ImageStereoFormat::operator ==(const ImageStereoFormat &rhs) const
	{
		return
			mChannels == rhs.mChannels and
			std::equal(mSlices.begin(), mSlices.end(), rhs.mSlices.begin(), rhs.mSlices.end());
	}

	inline constexpr bool ImageStereoFormat::operator !=(const ImageStereoFormat &rhs) const
	{
		return
			mChannels != rhs.mChannels or
			!std::equal(mSlices.begin(), mSlices.end(), rhs.mSlices.begin(), rhs.mSlices.end());
	}

	inline size_t ImageStereoFormat::hash_code() const
	{
		return
			Utils::combined_hash
			(
				mChannels,
				mSlices
			);
	}

	inline const Utils::enum_set<StereoChannel> &ImageStereoFormat::GetChannels() const
	{
		return mChannels;
	}

	inline const Utils::slice &ImageStereoFormat::GetPixelSlice(StereoChannel channel) const
	{
		const auto index = std::distance(mChannels.begin(), mChannels.find(channel));

		return mSlices.at(index);
	}

	inline boost::qvm::vec<size_t, 2> ImageStereoFormat::GetResolution(StereoChannel channel) const
	{
		const auto index = std::distance(mChannels.begin(), mChannels.find(channel));

		return mResolutions.at(index);
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Aux::Media::Video::ImageStereoFormat>
	{
		inline size_t operator ()(const Unicorn::Aux::Media::Video::ImageStereoFormat & obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
