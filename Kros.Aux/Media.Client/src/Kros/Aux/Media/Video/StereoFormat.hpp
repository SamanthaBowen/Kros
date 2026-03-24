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

#ifndef Kros_Aux_Media_Video_StereoFormat_hpp
#define Kros_Aux_Media_Video_StereoFormat_hpp

#include <map>
#include <Kros/Utils/enum_set.hpp>
#include <Kros/Utils/Hash/hash.hpp>

#include "StereoChannel.hpp"
#include "StereoEncoding.hpp"
#include "ImageStereoFormat.hpp"

namespace Kros::Aux::Media::Video
{
	class StereoFormat
	{
		public:
			static StereoFormat GetMonoFormat(const boost::qvm::vec<uint32_t, 2> &resolution);
			static StereoFormat GetStereoMultiimageFormat(const boost::qvm::vec<uint32_t, 2> &perEyeResolution);

			StereoFormat(std::vector<ImageStereoFormat> imageFormats);
			StereoFormat(const boost::qvm::vec<uint32_t, 2> &imageResolution, StereoEncoding encoding);

			bool operator ==(const StereoFormat &rhs) const;
			bool operator !=(const StereoFormat &rhs) const;
			size_t hash_code() const;

			constexpr size_t GetImageCount() const;
			Utils::enum_set<StereoChannel> GetChannels() const;
			constexpr size_t GetImageIndex(StereoChannel channel) const;
			constexpr const cupl::slice &GetImagePixelSlice(StereoChannel channel) const;
			boost::qvm::vec<size_t, 2> GetResolution(StereoChannel channel) const;
		private:
			std::vector<ImageStereoFormat> mImageFormats;
			std::map<StereoChannel, size_t> mImageIndexByChannel;
	};

	inline bool StereoFormat::operator ==(const StereoFormat &rhs) const
	{
		return std::equal(mImageFormats.begin(), mImageFormats.end(), rhs.mImageFormats.begin(), rhs.mImageFormats.end());
	}

	inline bool StereoFormat::operator !=(const StereoFormat &rhs) const
	{
		return !std::equal(mImageFormats.begin(), mImageFormats.end(), rhs.mImageFormats.begin(), rhs.mImageFormats.end());
	}

	inline size_t StereoFormat::hash_code() const
	{
		return Utils::collection_hash(mImageFormats);
	}

	inline constexpr size_t StereoFormat::GetImageCount() const
	{
		return mImageFormats.size();
	}

	inline Utils::enum_set<StereoChannel> StereoFormat::GetChannels() const
	{
		Utils::enum_set<StereoChannel> channels;

		for (auto channelImageIndexPair : mImageIndexByChannel)
			channels.insert(channelImageIndexPair.first);

		return channels;
	}
	
	inline constexpr size_t StereoFormat::GetImageIndex(StereoChannel channel) const
	{
		return mImageIndexByChannel.at(channel);
	}

	inline constexpr const cupl::slice &StereoFormat::GetImagePixelSlice(StereoChannel channel) const
	{
		return mImageFormats.at(GetImageIndex(channel)).GetPixelSlice(channel);
	}

	inline boost::qvm::vec<size_t, 2> StereoFormat::GetResolution(StereoChannel channel) const
	{
		return mImageFormats.at(GetImageIndex(channel)).GetResolution(channel);
	}

	inline size_t hash_value(const StereoFormat &obj)
	{
		return obj.hash_code();
	}
}

namespace std
{
	template <>
	struct hash<Kros::Aux::Media::Video::StereoFormat>
	{
		inline size_t operator ()(const Kros::Aux::Media::Video::StereoFormat & obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
