#ifndef Unicorn_Aux_Media_Video_PixelImageEncoding_hpp
#define Unicorn_Aux_Media_Video_PixelImageEncoding_hpp

#include "ImageEncoding.hpp"

namespace Unicorn::Aux::Media::Video
{
	enum class PixelImageEncoding :
		uint32_t
	{
		B8G8R8	= uint32_t(ImageEncoding::B8G8R8),
	};

	class PixelImageEncodingInfo
	{
		public:
			static constexpr std::optional<PixelImageEncodingInfo> TryGet(ImageEncoding encoding);

			constexpr PixelImageEncodingInfo(PixelImageEncoding encoding);

			constexpr operator PixelImageEncoding() const;
			constexpr operator ImageEncoding() const;

			constexpr size_t GetPixelDataSize() const;
		private:
			PixelImageEncoding mEncoding;
			size_t mPixelSize;
	};

	inline constexpr std::optional<PixelImageEncodingInfo> PixelImageEncodingInfo::TryGet(ImageEncoding encoding)
	{
		switch (encoding)
		{
			case ImageEncoding::B8G8R8:
				return PixelImageEncodingInfo(PixelImageEncoding(encoding));
				break;
			case ImageEncoding::UYVY:
			case ImageEncoding::YUYV:
			case ImageEncoding::Jpeg:
			case ImageEncoding::Mjpeg:
				return std::nullopt;
				break;
		}
	}

	inline constexpr PixelImageEncodingInfo::PixelImageEncodingInfo(PixelImageEncoding encoding) :
		mEncoding(encoding),
		mPixelSize(0)	// HACK: So compiler doesn't complain about uninitialized member in constexpr constructor.
	{
		switch (mEncoding)
		{
			case PixelImageEncoding::B8G8R8:
				mPixelSize = 3;
				break;
		}
	}

	inline constexpr PixelImageEncodingInfo::operator PixelImageEncoding() const
	{
		return mEncoding;
	}

	inline constexpr PixelImageEncodingInfo::operator ImageEncoding() const
	{
		return ImageEncoding(mEncoding);
	}

	inline constexpr size_t PixelImageEncodingInfo::GetPixelDataSize() const
	{
		return mPixelSize;
	}
}

#endif
