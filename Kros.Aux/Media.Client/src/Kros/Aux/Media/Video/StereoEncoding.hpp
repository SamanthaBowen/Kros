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

#ifndef Kros_Aux_Media_Video_StereoEncoding_hpp
#define Kros_Aux_Media_Video_StereoEncoding_hpp

#include <map>
#include <Kros/Utils/enum_set.hpp>
#include <Kros/Utils/Hash/hash.hpp>

#include "StereoChannel.hpp"
#include "ImageStereoFormat.hpp"

namespace Kros::Aux::Media::Video
{
	class StereoEncoding
	{
		public:
			static StereoEncoding GetMonoEncoding();
			static StereoEncoding GetSingleChannelEncoding(StereoChannel channel);
			static StereoEncoding GetSeparateImageEncoding(Utils::enum_set<StereoChannel> channels);

			StereoEncoding(ImageStereoEncoding imageEncoding);
			StereoEncoding(std::initializer_list<ImageStereoEncoding> imageEncodings);
			StereoEncoding(std::vector<ImageStereoEncoding> imageEncodings);

			bool operator ==(const StereoEncoding &rhs) const;
			bool operator !=(const StereoEncoding &rhs) const;
			size_t hash_code() const;
			
			constexpr size_t GetImageCount() const;
			constexpr const std::vector<ImageStereoEncoding> &GetImageEncodings() const;
			constexpr const ImageStereoEncoding &GetImageEncoding(size_t index) const;
		private:
			std::vector<ImageStereoEncoding> mImageEncodings;
	};

	inline StereoEncoding StereoEncoding::GetMonoEncoding()
	{
		return StereoEncoding(ImageStereoEncoding::WholeCenter);
	}

	inline StereoEncoding StereoEncoding::GetSingleChannelEncoding(StereoChannel channel)
	{
		switch (channel)
		{
			case StereoChannel::Center:
				return StereoEncoding(ImageStereoEncoding::WholeCenter);
			case StereoChannel::Left:
				return StereoEncoding(ImageStereoEncoding::WholeLeft);
			case StereoChannel::Right:
				return StereoEncoding(ImageStereoEncoding::WholeRight);
		}
	}

	inline StereoEncoding StereoEncoding::GetSeparateImageEncoding(Utils::enum_set<StereoChannel> channels)
	{
		std::vector<ImageStereoEncoding> imageEncodings;

		for (auto channel : channels)
		{
			switch (channel)
			{
				case StereoChannel::Center:
					imageEncodings.push_back(ImageStereoEncoding::WholeCenter);
					break;
				case StereoChannel::Left:
					imageEncodings.push_back(ImageStereoEncoding::WholeLeft);
					break;
				case StereoChannel::Right:
					imageEncodings.push_back(ImageStereoEncoding::WholeRight);
					break;
			}
		}

		return StereoEncoding(std::move(imageEncodings));
	}

	inline StereoEncoding::StereoEncoding(ImageStereoEncoding imageEncoding) :
		mImageEncodings({ imageEncoding })
	{
	}

	inline StereoEncoding::StereoEncoding(std::initializer_list<ImageStereoEncoding> imageEncodings) :
		mImageEncodings(imageEncodings)
	{
	}

	inline StereoEncoding::StereoEncoding(std::vector<ImageStereoEncoding> imageEncodings) :
		mImageEncodings(std::move(imageEncodings))
	{
	}

	inline bool StereoEncoding::operator ==(const StereoEncoding &rhs) const
	{
		return std::equal(mImageEncodings.begin(), mImageEncodings.end(), rhs.mImageEncodings.begin(), rhs.mImageEncodings.end());
	}

	inline bool StereoEncoding::operator !=(const StereoEncoding &rhs) const
	{
		return !std::equal(mImageEncodings.begin(), mImageEncodings.end(), rhs.mImageEncodings.begin(), rhs.mImageEncodings.end());
	}

	inline size_t StereoEncoding::hash_code() const
	{
		return Utils::collection_hash(mImageEncodings);
	}

	inline constexpr size_t StereoEncoding::GetImageCount() const
	{
		return mImageEncodings.size();
	}

	inline constexpr const std::vector<ImageStereoEncoding> &StereoEncoding::GetImageEncodings() const
	{
		return mImageEncodings;
	}

	constexpr const ImageStereoEncoding &StereoEncoding::GetImageEncoding(size_t index) const
	{
		return mImageEncodings[index];
	}
}

namespace std
{
	template <>
	struct hash<Kros::Aux::Media::Video::StereoEncoding>
	{
		inline size_t operator ()(const Kros::Aux::Media::Video::StereoEncoding & obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
