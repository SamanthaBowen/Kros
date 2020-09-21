#ifndef Unicorn_Xr_detail_OgreMediaConvert_hpp
#define Unicorn_Xr_detail_OgreMediaConvert_hpp

#include <Unicorn/Aux/Graphics/Colors/Color.hpp>
#include <Unicorn/Aux/Media/Video/PixelImageEncoding.hpp>
#include <OgreColourValue.h>
#include <OgrePixelFormat.h>

namespace Unicorn::Xr::detail
{
	inline Ogre::ColourValue ToOgre(Unicorn::Aux::Graphics::Colors::Colora obj)
	{
		// TODO: Make sure that Ogre is using the correct color space.
		return Ogre::ColourValue(obj.Red, obj.Green, obj.Blue, obj.Alpha);
	}

	inline constexpr Aux::Media::Video::PixelImageEncoding ToUnicorn(Ogre::PixelFormat obj)
	{
		switch (obj)
		{
			//case Ogre::PixelFormat::PF_R8G8B8:
			case Ogre::PixelFormat::PF_BYTE_RGB:
				return Aux::Media::Video::PixelImageEncoding::R8G8B8;
			//case Ogre::PixelFormat::PF_B8G8R8:
			case Ogre::PixelFormat::PF_BYTE_BGR:
				return Aux::Media::Video::PixelImageEncoding::B8G8R8;
			//case Ogre::PixelFormat::PF_R8G8B8A8:
			case Ogre::PixelFormat::PF_BYTE_RGBA:
				return Aux::Media::Video::PixelImageEncoding::R8G8B8A8;
			//case Ogre::PixelFormat::PF_A8R8G8B8:
			//case Ogre::PixelFormat::PF_BYTE_ARGB:
				//return Aux::Media::Video::PixelImageEncoding::A8R8G8B8;
			default:
				throw std::logic_error("Internal Unicorn Error: Specified Image Encoding not Yet Supported");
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
			case Aux::Media::Video::PixelImageEncoding::R8G8B8A8:
				//return Ogre::PixelFormat::PF_R8G8B8A8;
				return Ogre::PixelFormat::PF_BYTE_RGBA;
			case Aux::Media::Video::PixelImageEncoding::A8R8G8B8:
				//return Ogre::PixelFormat::PF_A8R8G8B8;
				//return Ogre::PixelFormat::PF_ARGB;
				throw std::logic_error("Internal Unicorn Error: Not yet supported.");
		}

		throw std::invalid_argument("Invalid Enum Value");
	}
}

#endif
