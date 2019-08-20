#ifndef Unicorn_Xr_detail_Text_Glyph_hpp
#define Unicorn_Xr_detail_Text_Glyph_hpp

#include <cstdint>
#include <OgreCommon.h>
#include <OgreVector2.h>

namespace Unicorn::Xr::detail::Text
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
		return !isspace(char32_t(Index)) or (char32_t(Index) == U'\n');
	}
}

#endif
