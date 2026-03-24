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

#ifndef Kros_Aux_Media_Video_Fourcc_hpp
#define Kros_Aux_Media_Video_Fourcc_hpp

#include "ImageEncoding.hpp"

namespace Kros::Aux::Media::Video
{
	constexpr uint32_t GetFourccCode(const char (&name)[5])
	{
		if (name[4] != '\0')
			throw std::invalid_argument("FourCC name must be a 4-codeunit string.");

		return
			(uint8_t(name[0]) << 0) |
			(uint8_t(name[1]) << 8) |
			(uint8_t(name[2]) << 16) |
			(uint8_t(name[3]) << 24);
	}

	//! \brief Represents a FourCC (Four Character Code) that is used by some systems to identify video encodings.
	enum class Fourcc :
		uint32_t
	{
		BGR3	= GetFourccCode("BGR3"),	//!< \brief 1 Pixel  = B8 G8 R8
		RGB3	= GetFourccCode("RGB3"),	//!< \brief 1 Pixel  = R8 G8 B8
		UYVY	= GetFourccCode("UYVY"),	//!< \brief 2 Pixels =  U Y0  V Y1
		YUYV	= GetFourccCode("YUYV"),	//!< \brief 2 Pixels = Y0  U Y1  V
		JPEG	= GetFourccCode("JPEG"),	//!< \brief JPEG
		MJPG	= GetFourccCode("MJPG"),	//!< \brief Motion JPEG
	}

	inline constexpr operator Fourcc(ImageEncoding obj)
	{
		switch (obj)
		{
			case ImageEncoding::B8G8R8:
				return Fourcc::BGR3;
			case ImageEncoding::R8G8B8:
				return Fourcc::RGB3;
			case ImageEncoding::UYVY:
				return Fourcc::UYVY;
			case ImageEncoding::YUYV:
				return Fourcc::YUYV;
			case ImageEncoding::Jpeg:
				return Fourcc::JPEG;
			case ImageEncoding::Mjpeg:
				return Fourcc::MJPG;

			case ImageEncoding::B8G8R8A8:
				throw std::logic_error("FourCC code for B8 G8 R8 A8 not known or supported.");
			// TODO: "RGBA"/"AB24"?
			case ImageEncoding::R8G8B8A8:
				throw std::logic_error("FourCC code for R8 G8 B8 A8 not known or supported.");
		}
	}

	inline constexpr operator ImageEncoding(Fourcc obj)
	{
		switch (obj)
		{
			case Fourcc::BGR3:
				return ImageEncoding::B8G8R8;
			case Fourcc::RGB3:
				return ImageEncoding::R8G8B8;
			case Fourcc::UYVY:
				return ImageEncoding::UYVY;
			case Fourcc::YUYV:
				return ImageEncoding::YUYV;
			case Fourcc::JPEG:
				return ImageEncoding::Jpeg;
			case Fourcc::MJPG:
				return ImageEncoding::Mjpeg;
		}
	}
}

#endif
