#ifndef Unicorn_Xr_detail_Text_GlyphPlacement_hpp
#define Unicorn_Xr_detail_Text_GlyphPlacement_hpp

#include <OgreVector2.h>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Glyph.hpp"

namespace Unicorn::Xr::detail::Text
{
	class GlyphPlacement
	{
		public:
			GlyphPlacement
			(
				Utils::Text::utf32::text_iterator textPosition, const Glyph &glyph,
				Ogre::Vector2 position, Ogre::Vector2 offset, Ogre::Vector2 advance
			);

			Utils::Text::utf32::text_iterator GetTextPosition() const;
			const Glyph &GetGlyph() const;
			Ogre::Vector2 GetPosition() const;
			Ogre::Vector2 GetOffset() const;
			Ogre::Vector2 GetAdvance() const;
		private:
			Utils::Text::utf32::text_iterator mTextPosition;
			Glyph mGlyph;
			Ogre::Vector2 mPosition;
			Ogre::Vector2 mOffset;
			Ogre::Vector2 mAdvance;
	};

	inline GlyphPlacement::GlyphPlacement
	(
		Utils::Text::utf32::text_iterator textPosition,
		const Glyph &glyph,
		Ogre::Vector2 position, Ogre::Vector2 offset, Ogre::Vector2 advance
	) :
		mTextPosition(textPosition),
		mGlyph(glyph),
		mPosition(position),
		mOffset(offset),
		mAdvance(advance)
	{
	}

	inline Utils::Text::utf32::text_iterator GlyphPlacement::GetTextPosition() const
	{
		return mTextPosition;
	}

	inline const Glyph &GlyphPlacement::GetGlyph() const
	{
		return mGlyph;
	}

	inline Ogre::Vector2 GlyphPlacement::GetPosition() const
	{
		return mPosition;
	}

	inline Ogre::Vector2 GlyphPlacement::GetOffset() const
	{
		return mOffset;
	}

	inline Ogre::Vector2 GlyphPlacement::GetAdvance() const
	{
		return mAdvance;
	}
}

#endif
