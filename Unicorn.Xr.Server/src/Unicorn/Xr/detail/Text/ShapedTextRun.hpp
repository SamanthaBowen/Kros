#ifndef Unicorn_Xr_detail_Text_ShapedTextRun_hpp
#define Unicorn_Xr_detail_Text_ShapedTextRun_hpp

// HACK: Without these, OgreCommon.h causes compile errors.
#include <map>
#include <string>
#include <vector>

#include <OgreFont.h>
#include <OgreVector2.h>
#include <Unicorn/Utils/Text/utf.hpp>

#include "GlyphPlacement.hpp"

namespace Unicorn::Xr::detail::Text
{
	class ShapedTextRun
	{
		public:
			ShapedTextRun(Utils::Text::utf32::text_iterator begin, Utils::Text::utf32::text_iterator end);

			const std::pair<Utils::Text::utf32::text_iterator, Utils::Text::utf32::text_iterator> &GetTextRange() const;
			const std::vector<GlyphPlacement> &GetGlyphs() const;
			size_t GetVisibleGlyphCount() const;
			Ogre::Vector2 GetCaretPosition(const Utils::Text::utf32::text_iterator &textPosition) const;
			Ogre::RealRect GetRectangle() const;

			void AppendGlyph
			(
				Utils::Text::utf32::text_iterator textPosition, Glyph glyph,
				Ogre::Vector2 offset, Ogre::Vector2 advance
			);
		private:
			std::pair<Utils::Text::utf32::text_iterator, Utils::Text::utf32::text_iterator> mText;
			std::vector<GlyphPlacement> mGlyphs;
			Ogre::Vector2 mPen;
			Ogre::RealRect mRectangle;

			size_t GetCharacterGlyphIndex(const Utils::Text::utf32::text_iterator &textPosition) const;
			size_t GetCharacterGlyphCharCount(size_t glyphIndex) const;
	};
}

#endif
