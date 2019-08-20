#ifndef Unicorn_Xr_detail_Text_GlyphSet_hpp
#define Unicorn_Xr_detail_Text_GlyphSet_hpp

#include <OgreFont.h>

#include "Glyph.hpp"

namespace Unicorn::Xr::detail::Text
{
	class GlyphSet
	{
		public:
			Glyph GetGlyph(uint32_t glyphIndex) const;
			Glyph GetGlyphByCodepoint(char32_t codepoint) const;

			void SetFont(Ogre::FontPtr font);
			void SetCharacterHeight(Ogre::Real characterHeight);
		private:
			Ogre::FontPtr mFont;
			Ogre::Real mCharacterHeight;
	};
}

#endif
