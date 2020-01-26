#ifndef Unicorn_Aux_Media_Video_StereoEncoding_hpp
#define Unicorn_Aux_Media_Video_StereoEncoding_hpp

#include <map>
#include <Unicorn/Utils/enum_set.hpp>
#include <Unicorn/Utils/Hash/hash.hpp>

#include "StereoChannel.hpp"
#include "ImageStereoFormat.hpp"

namespace Unicorn::Aux::Media::Video
{
	class StereoEncoding
	{
		public:
			StereoEncoding(ImageStereoEncoding imageEncoding);
			StereoEncoding(std::vector<ImageStereoEncoding> imageEncodings);

			bool operator ==(const StereoEncoding &rhs) const;
			bool operator !=(const StereoEncoding &rhs) const;
			size_t hash_code() const;
			
			constexpr size_t GetImageCount() const;
			constexpr const std::vector<ImageStereoEncoding> &GetImageEncodings() const;
		private:
			std::vector<ImageStereoEncoding> mImageEncodings;
	};

	inline StereoEncoding::StereoEncoding(ImageStereoEncoding imageEncoding) :
		mImageEncodings({ imageEncoding })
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
}

namespace std
{
	template <>
	struct hash<Unicorn::Aux::Media::Video::StereoEncoding>
	{
		inline size_t operator ()(const Unicorn::Aux::Media::Video::StereoEncoding & obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
