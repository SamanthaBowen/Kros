#include "GlyphSet.hpp"

using namespace Ogre;
using namespace Kros::XrUi::detail::Text;

namespace
{
	Real GetCharacterWidth(const FontPtr &font, char32_t codepoint, Real characterHeight)
	{
		switch (codepoint)
		{
			case U' ':
				return font->getGlyphAspectRatio(U'_') * characterHeight;
				break;
			default:
				return font->getGlyphAspectRatio(codepoint) * characterHeight;
				break;
		}
	}
}

Glyph GlyphSet::GetGlyph(uint32_t glyphIndex) const
{
	Glyph glyph;

	glyph.Index = glyphIndex;
	glyph.Size = { GetCharacterWidth(mFont, char32_t(glyphIndex), mCharacterHeight), mCharacterHeight };

	// HACK: OGRE does not like space glyph.
	if (glyphIndex != uint32_t(U' '))
		glyph.TextureCoordinates = mFont->getGlyphTexCoords(char32_t(glyphIndex));
	else
		glyph.TextureCoordinates = Ogre::FloatRect(0, 0, 0, 0);

	return glyph;
}

Glyph GlyphSet::GetGlyphByCodepoint(char32_t codepoint) const
{
	return GetGlyph(uint32_t(codepoint));
}

void GlyphSet::SetFont(FontPtr font)
{
	mFont = move(font);
}

void GlyphSet::SetCharacterHeight(Real characterHeight)
{
	mCharacterHeight = characterHeight;
}
