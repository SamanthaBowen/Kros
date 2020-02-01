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

	class ImageEncodingInfo
	{
		public:
			constexpr ImageEncodingInfo(const PixelImageEncodingInfo &other);
			constexpr ImageEncodingInfo(ImageEncoding encoding);

			constexpr operator ImageEncoding() const;

			// TODO: Macropixel information for Chroma Subsampled encodings.
			constexpr std::optional<size_t> GetPixelDataSize() const;
		private:
			ImageEncoding mEncoding;
			std::optional<size_t> mPixelSize;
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

	inline constexpr ImageEncodingInfo::ImageEncodingInfo(const PixelImageEncodingInfo &other) :
		mEncoding(ImageEncoding(other)),
		mPixelSize(other.GetPixelDataSize())
	{
	}

	inline constexpr ImageEncodingInfo::ImageEncodingInfo(ImageEncoding encoding) :
		mEncoding(encoding)
	{
		switch (mEncoding)
		{
			case ImageEncoding::B8G8R8:
				mPixelSize = PixelImageEncodingInfo((PixelImageEncoding)(mEncoding)).GetPixelDataSize();
				break;
			case ImageEncoding::UYVY:
			case ImageEncoding::YUYV:
			case ImageEncoding::Jpeg:
			case ImageEncoding::Mjpeg:
				mPixelSize = std::nullopt;
				break;
		}
	}

	inline constexpr ImageEncodingInfo::operator ImageEncoding() const
	{
		return mEncoding;
	}

	inline constexpr std::optional<size_t> ImageEncodingInfo::GetPixelDataSize() const
	{
		return mPixelSize;
	}
}

#endif
