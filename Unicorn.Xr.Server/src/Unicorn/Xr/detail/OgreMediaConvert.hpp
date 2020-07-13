#ifndef Unicorn_Xr_detail_OgreMediaConvert_hpp
#define Unicorn_Xr_detail_OgreMediaConvert_hpp

#include <Unicorn/Aux/Media/Video/PixelImageEncoding.hpp>
#include <OgrePixelFormat.h>

namespace Unicorn::Xr::detail
{
	inline constexpr Aux::Media::Video::PixelImageEncoding ToUnicorn(Ogre::PixelFormat obj)
	{
		switch (obj)
		{
			case Ogre::PixelFormat::PF_R8G8B8:
				return Aux::Media::Video::PixelImageEncoding::R8G8B8;
			case Ogre::PixelFormat::PF_B8G8R8:
				return Aux::Media::Video::PixelImageEncoding::B8G8R8;
			case Ogre::PixelFormat::PF_R8G8B8A8:
				return Aux::Media::Video::PixelImageEncoding::R8G8B8A8;
			case Ogre::PixelFormat::PF_A8R8G8B8:
				return Aux::Media::Video::PixelImageEncoding::A8R8G8B8;
			default:
				throw std::logic_error("Internal Unicorn Error: Specified Image Encoding not Yet Supported");
		}
	}

	inline constexpr Ogre::PixelFormat ToOgre(Aux::Media::Video::PixelImageEncoding obj)
	{
		switch (obj)
		{
			case Aux::Media::Video::PixelImageEncoding::R8G8B8:
				return Ogre::PixelFormat::PF_R8G8B8;
			case Aux::Media::Video::PixelImageEncoding::B8G8R8:
				return Ogre::PixelFormat::PF_B8G8R8;
			case Aux::Media::Video::PixelImageEncoding::R8G8B8A8:
				return Ogre::PixelFormat::PF_R8G8B8A8;
			case Aux::Media::Video::PixelImageEncoding::A8R8G8B8:
				return Ogre::PixelFormat::PF_A8R8G8B8;
		}

		throw std::invalid_argument("Invalid Enum Value");
	}
}

#endif
