#ifndef Unicorn_Xr_detail_Fonts_Glyph_hpp
#define Unicorn_Xr_detail_Fonts_Glyph_hpp

#include <cstdint>
#include <OgreCommon.h>
#include <OgreVector2.h>

namespace Unicorn::Xr::detail::Fonts
{
	struct Glyph
	{
		uint32_t Index;
		Ogre::FloatRect TextureCoordinates;
		Ogre::Vector2 Size;

		bool GetIsVisible() const;
	};

	inline bool Glyph::GetIsVisible() const
	{
		return Index != 0;
	}
}

#endif
