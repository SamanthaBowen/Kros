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

#ifndef Kros_XrUi_detail_OgreMediaConvert_hpp
#define Kros_XrUi_detail_OgreMediaConvert_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>
#include <Kros/Aux/Media/Video/PixelImageEncoding.hpp>
#include <OgreColourValue.h>
#include <OgrePixelFormat.h>

namespace Kros::XrUi::detail
{
	inline Ogre::ColourValue ToOgre(Kros::Aux::Graphics::Colors::Colora obj)
	{
		// TODO: Make sure that Ogre is using the correct color space.
		return Ogre::ColourValue(obj.Red, obj.Green, obj.Blue, obj.Alpha);
	}

	inline constexpr Aux::Media::Video::PixelImageEncoding ToKros(Ogre::PixelFormat obj)
	{
		switch (obj)
		{
			//case Ogre::PixelFormat::PF_R8G8B8:
			case Ogre::PixelFormat::PF_BYTE_RGB:
				return Aux::Media::Video::PixelImageEncoding::R8G8B8;
			//case Ogre::PixelFormat::PF_B8G8R8:
			case Ogre::PixelFormat::PF_BYTE_BGR:
				return Aux::Media::Video::PixelImageEncoding::B8G8R8;
			//case Ogre::PixelFormat::PF_B8G8R8A8:
			case Ogre::PixelFormat::PF_BYTE_BGRA:
				return Aux::Media::Video::PixelImageEncoding::B8G8R8A8;
			//case Ogre::PixelFormat::PF_R8G8B8A8:
			case Ogre::PixelFormat::PF_BYTE_RGBA:
				return Aux::Media::Video::PixelImageEncoding::R8G8B8A8;
			//case Ogre::PixelFormat::PF_A8R8G8B8:
			//case Ogre::PixelFormat::PF_BYTE_ARGB:
				//return Aux::Media::Video::PixelImageEncoding::A8R8G8B8;
			default:
				throw std::logic_error("Internal Kros Error: Specified Image Encoding not Yet Supported");
		}
	}

	inline constexpr Ogre::PixelFormat ToOgre(Aux::Media::Video::PixelImageEncoding obj)
	{
		// NOTE: This throws.
		//if (Ogre::PixelUtil::getFlags(Ogre::PixelFormat::PF_B8G8R8) & Ogre::PFF_NATIVEENDIAN)
		//	throw std::logic_error("Native Dankness");

		switch (obj)
		{
			case Aux::Media::Video::PixelImageEncoding::R8G8B8:
				//return Ogre::PixelFormat::PF_R8G8B8;
				return Ogre::PixelFormat::PF_BYTE_RGB;
			case Aux::Media::Video::PixelImageEncoding::B8G8R8:
				//return Ogre::PixelFormat::PF_B8G8R8;
				return Ogre::PixelFormat::PF_BYTE_BGR;
			case Aux::Media::Video::PixelImageEncoding::B8G8R8A8:
				//return Ogre::PixelFormat::PF_B8G8R8A8;
				return Ogre::PixelFormat::PF_BYTE_BGRA;
			case Aux::Media::Video::PixelImageEncoding::R8G8B8A8:
				//return Ogre::PixelFormat::PF_R8G8B8A8;
				return Ogre::PixelFormat::PF_BYTE_RGBA;
			case Aux::Media::Video::PixelImageEncoding::A8R8G8B8:
				//return Ogre::PixelFormat::PF_A8R8G8B8;
				//return Ogre::PixelFormat::PF_ARGB;
				throw std::logic_error("Internal Kros Error: Not yet supported.");
		}

		throw std::invalid_argument("Invalid Enum Value");
	}
}

#endif
