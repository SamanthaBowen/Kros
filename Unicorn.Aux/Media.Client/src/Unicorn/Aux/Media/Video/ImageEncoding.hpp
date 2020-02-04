#ifndef Unicorn_Aux_Media_Video_ImageEncoding_hpp
#define Unicorn_Aux_Media_Video_ImageEncoding_hpp

#include <optional>
#include <stdexcept>

namespace Unicorn::Aux::Media::Video
{
	constexpr uint32_t GetFourccCode(const char (&name)[5])
	{
		if (name[4] != '\0')
			throw std::invalid_argument("FourCC name must be a 4-codeunit string.");

		// TODO: Are the result going to be wrong in big-endian mode?
		return
			(uint8_t(name[0]) << 0) |
			(uint8_t(name[1]) << 8) |
			(uint8_t(name[2]) << 16) |
			(uint8_t(name[3]) << 24);
	}

	/*!
		\brief An image encoding scheme that can either be used for whole frame images or interlaced fields.

		Values match conventional FourCC values.
	*/
	enum class ImageEncoding :
		uint32_t
	{
		// RGB Pixel Formats
		B8G8R8	= GetFourccCode("BGR3"),	//!< \brief 1 Pixel = 3 Bytes = B G R
		// TODO: More Packed RGB Formats

		// YUV Macropixel Formats
		UYVY	= GetFourccCode("UYVY"),	//!< \brief 2 Pixels = 4 Bytes =  U Y0  V Y1
		YUYV	= GetFourccCode("YUYV"),	//!< \brief 2 Pixels = 4 Bytes = Y0  U Y1  V

		// Compressed Formats
		Jpeg	= GetFourccCode("JPEG"),	//!< \brief JPEG
		Mjpeg	= GetFourccCode("MJPG"),	//!< \brief Motion JPEG
	};

	class PixelImageEncodingInfo;

	/*
	class ImageEncodingInfo
	{
		public:
			ImageEncodingInfo(const MacropixelImageEncodingInfo &other);
			constexpr ImageEncodingInfo(const PixelImageEncodingInfo &other);
			constexpr ImageEncodingInfo(ImageEncoding encoding);

			constexpr operator ImageEncoding() const;

			// TODO: Macropixel information for Chroma Subsampled encodings.
			constexpr std::optional<size_t> GetPixelDataSize() const;
		private:
			ImageEncoding mEncoding;
			std::optional<size_t> mPixelSize;
	};
	*/
}

#include "MacropixelImageEncoding.hpp"
#include "PixelImageEncoding.hpp"

namespace Unicorn::Aux::Media::Video
{
	/*
	inline ImageEncodingInfo::ImageEncodingInfo(const MacropixelImageEncodingInfo &other) :
		mEncoding(ImageEncoding(other)),
		mPixelSize(other.GetIsMacropixelPixel() ? make_optional(other.GetMacropixelDataSize()) : std::nullopt)
	{
	}

	inline constexpr ImageEncodingInfo::ImageEncodingInfo(const PixelImageEncodingInfo &other) :
		mEncoding(ImageEncoding(other)),
		mPixelSize(other.GetPixelDataSize())
	{
	}

	inline constexpr ImageEncodingInfo::ImageEncodingInfo(ImageEncoding encoding) :
		mEncoding(encoding)
	{
		if (const auto &pixelInfo = PixelImageEncodingInfo::TryGet(encoding))
			mPixelSize = pixelInfo.GetPixelDataSize();
		else
			mPixelSize = std::nullopt;
	}

	inline constexpr ImageEncodingInfo::operator ImageEncoding() const
	{
		return mEncoding;
	}

	inline constexpr std::optional<size_t> ImageEncodingInfo::GetPixelDataSize() const
	{
		return mPixelSize;
	}
	*/
}

#endif
