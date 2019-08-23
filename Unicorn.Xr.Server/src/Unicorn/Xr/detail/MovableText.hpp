#ifndef Unicorn_Xr_detail_MovableText_hpp
#define Unicorn_Xr_detail_MovableText_hpp

// Inspiration and Plenty of Code from http://www.ogre3d.org/tikiwiki/tiki-index.php?page=MovableText, which is placed in the Public Domain.
// https://wiki.ogre3d.org/Public+Domain+Unlicense

#include <string>

#include <OgreFont.h>
#include <OgreSimpleRenderable.h>
#include <OgreRenderOperation.h>

#include <Unicorn/Utils/Text/utf.hpp>

#include "Fonts/FontRasterization.hpp"
#include "Text/GlyphSet.hpp"
#include "Text/ShapedTextRun.hpp"

namespace Unicorn::Xr::detail
{
	class MovableText :
		public Ogre::SimpleRenderable
	{
		public:
			MovableText();

			Ogre::Real GetMaxWidth() const;
			Ogre::Real GetMaxHeight() const;

			Ogre::Vector3 GetCaretPosition(size_t line, size_t lineChar, const std::u32string &lineText) const;
			std::pair<size_t, size_t> GetCaretLineAndLineChar(const Ogre::Vector3 &position) const;

			bool GetMutliline() const;

			void SetFontAndMaterial(const Ogre::FontPtr &font, const Ogre::MaterialPtr &material);
			void SetCharacterHeight(Ogre::Real characterHeight);
			void SetLineHeightRatio(Ogre::Real lineHeightRatio);
			void SetAlignment(const Ogre::Vector2 &alignment);
			void SetColour(const Ogre::ColourValue &colour);
			void SetDoubleSided(bool doubleSided);
			void SetMultiline(bool multiline);
			void SetText(const std::u32string &textUtf32);
			void SetText(std::u32string &&textUtf32);
		protected:
			virtual void getRenderOperation(Ogre::RenderOperation& op) override;
			virtual Ogre::Real getSquaredViewDepth(const Ogre::Camera *cam) const override;
			virtual Ogre::Real getBoundingRadius() const override;
		private:
			bool mNeedsUpdate;

			Ogre::FontPtr mFont;
			detail::Text::GlyphSet mGlyphSet;
			std::optional<Fonts::FontRasterization> mFontRasterization;

			Ogre::Real mCharacterHeight;
			Ogre::Real mLineHeightRatio;
			Ogre::Vector2 mAlignment;
			Ogre::ColourValue mColour;
			bool mDoubleSided;
			bool mMultiline;
			Utils::Text::utf32 mText;
			std::vector<detail::Text::ShapedTextRun> mShapedTextLines;

			size_t mLineCount;
			Ogre::Real mMaxWidth;
			Ogre::Real mMaxHeight;

			void UpdateShapedText();
			void ShapeTextLine(detail::Text::ShapedTextRun &shapedTextLine);

			void Draw();
			void DrawShapedText(const detail::Text::ShapedTextRun &shapedText, void *&buf, Ogre::Vector3 left);
	};
}

#endif
