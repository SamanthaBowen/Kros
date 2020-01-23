#ifndef Unicorn_Aux_Media_Video_StereoFormat_hpp
#define Unicorn_Aux_Media_Video_StereoFormat_hpp

#include <Unicorn/Utils/enum_set.hpp>

#include "StereoChannel.hpp"

namespace Unicorn::Aux::Media::Video
{
	class StereoFormat
	{
		public:
			static const StereoFormat Mono;
			static const StereoFormat Stereo;

			StereoFormat(Utils::enum_set<StereoChannel> channels);

			constexpr bool operator ==(const StereoFormat &rhs) const;
			constexpr bool operator !=(const StereoFormat &rhs) const;
			constexpr size_t hash_code() const;

			constexpr const Utils::enum_set<StereoChannel> &GetChannels() const;
		private:
			Utils::enum_set<StereoChannel> mChannels;
	};

	inline StereoFormat::StereoFormat(Utils::enum_set<StereoChannel> channels) :
		mChannels(channels)
	{
	}

	inline constexpr bool StereoFormat::operator ==(const StereoFormat &rhs) const
	{
		return mChannels == rhs.mChannels;
	}

	inline constexpr bool StereoFormat::operator !=(const StereoFormat &rhs) const
	{
		return mChannels != rhs.mChannels;
	}

	inline constexpr size_t StereoFormat::hash_code() const
	{
		return mChannels.hash_code();
	}

	inline constexpr const Utils::enum_set<StereoChannel> &StereoFormat::GetChannels() const
	{
		return mChannels;
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Aux::Media::Video::StereoFormat>
	{
		constexpr size_t operator ()(const Unicorn::Aux::Media::Video::StereoFormat & obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
