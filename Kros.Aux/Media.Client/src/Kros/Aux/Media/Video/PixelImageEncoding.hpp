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

#ifndef Kros_Aux_Media_Video_PixelImageEncoding_hpp
#define Kros_Aux_Media_Video_PixelImageEncoding_hpp

#include "ImageEncoding.hpp"
#include "MacropixelImageEncoding.hpp"

namespace Kros::Aux::Media::Video
{
	//! \brief An encoding scheme for Images where pixels are encoded independently.
	enum class PixelImageEncoding
	{
		B8G8R8		= std::underlying_type_t<MacropixelImageEncoding>(MacropixelImageEncoding::B8G8R8),
		R8G8B8		= std::underlying_type_t<MacropixelImageEncoding>(MacropixelImageEncoding::R8G8B8),
		B8G8R8A8	= std::underlying_type_t<MacropixelImageEncoding>(MacropixelImageEncoding::B8G8R8A8),
		R8G8B8A8	= std::underlying_type_t<MacropixelImageEncoding>(MacropixelImageEncoding::R8G8B8A8),
		A8R8G8B8	= std::underlying_type_t<MacropixelImageEncoding>(MacropixelImageEncoding::A8R8G8B8),
	};

	class PixelImageEncodingInfo
	{
		public:
			static constexpr std::optional<PixelImageEncodingInfo> TryGet(ImageEncoding encoding);

			constexpr PixelImageEncodingInfo(PixelImageEncoding encoding);

			constexpr operator PixelImageEncoding() const;
			constexpr operator MacropixelImageEncoding() const;
			constexpr operator ImageEncoding() const;

			int GetOpencvMatType() const;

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
			case ImageEncoding::R8G8B8:
			case ImageEncoding::B8G8R8A8:
			case ImageEncoding::R8G8B8A8:
			case ImageEncoding::A8R8G8B8:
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
			// Red, Green, and Blue bytes
			case PixelImageEncoding::B8G8R8:
			case PixelImageEncoding::R8G8B8:
				mPixelSize = 3;
				break;

			// Red, Green, Blue, and Alpha bytes
			case PixelImageEncoding::B8G8R8A8:
			case PixelImageEncoding::R8G8B8A8:
			case PixelImageEncoding::A8R8G8B8:
				mPixelSize = 4;
				break;
		}
	}

	inline constexpr PixelImageEncodingInfo::operator PixelImageEncoding() const
	{
		return mEncoding;
	}

	inline constexpr PixelImageEncodingInfo::operator MacropixelImageEncoding() const
	{
		return MacropixelImageEncoding(mEncoding);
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
