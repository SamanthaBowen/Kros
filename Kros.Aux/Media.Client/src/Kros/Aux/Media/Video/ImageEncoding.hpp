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

#ifndef Kros_Aux_Media_Video_ImageEncoding_hpp
#define Kros_Aux_Media_Video_ImageEncoding_hpp

#include <optional>
#include <stdexcept>

namespace Kros::Aux::Media::Video
{
	//! \brief An image encoding scheme that can either be used for whole frame images or interlaced fields.
	enum class ImageEncoding
	{
		// RGB Pixel Formats
		B8G8R8,		//!< \brief 1 Pixel = 3 Bytes = B G R
		R8G8B8,		//!< \brief 1 Pixel = 3 Bytes = R G B
		// TODO: More Packed RGB Formats

		// RGBA Pixel Formats
		B8G8R8A8,	//!< \brief 1 Pixel = 4 Bytes = B G R A
		R8G8B8A8,	//!< \brief 1 Pixel = 4 Bytes = R G B A
		A8R8G8B8,	//!< \brief 1 Pixel = 4 Bytes = A R G B
		// TODO: BGRA32, ABGR32

		// YUV Macropixel Formats
		UYVY,		//!< \brief 2 Pixels = 4 Bytes =  U Y0  V Y1
		YUYV,		//!< \brief 2 Pixels = 4 Bytes = Y0  U Y1  V

		// TODO: YCbCr Formats

		// Compressed Formats
		Jpeg,		//!< \brief JPEG
		Mjpeg,		//!< \brief Motion JPEG
	};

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

namespace Kros::Aux::Media::Video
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
