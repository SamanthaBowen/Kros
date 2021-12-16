#ifndef Kros_XrUi_Scenes_Fonts_detail_GlyphRasterizationImpl_hpp
#define Kros_XrUi_Scenes_Fonts_detail_GlyphRasterizationImpl_hpp

#include <freetype2/ft2build.h>
#include <freetype/freetype.h>
#include <freetype/ftglyph.h>

#include "Kros/XrUi/Scenes/Images/Image.hpp"

#include "../FontRasterization.hpp"

namespace Kros::XrUi::Scenes::Fonts::detail
{
	struct GlyphRasterizationImpl
	{
		FontRasterization FontRasterization;
		uint32_t Index;
		FT_BitmapGlyph Freetype;

		GlyphRasterizationImpl(class FontRasterization fontRasterization, uint32_t index);
		~GlyphRasterizationImpl();
	};
}

#endif
