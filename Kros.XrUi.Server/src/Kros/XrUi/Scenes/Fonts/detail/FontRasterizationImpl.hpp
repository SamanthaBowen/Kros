#ifndef Kros_XrUi_Scenes_Fonts_detail_FontRasterizationImpl_hpp
#define Kros_XrUi_Scenes_Fonts_detail_FontRasterizationImpl_hpp

#include <map>

#include <freetype2/ft2build.h>
#include <freetype/freetype.h>

#include <harfbuzz/hb.h>

#include "../Font.hpp"

namespace Kros::XrUi::Scenes::Fonts::detail
{
	struct FontRasterizationImpl
	{
		using Length = boost::units::quantity<boost::units::si::length>;
		using Density = decltype(1.0 / std::declval<Length>());

		Font Font;
		boost::qvm::vec<Density, 2> PixelDensity;
		FT_Size FreetypeSize;

		// TODO: Clean the cache occasionally.
		std::map<uint32_t, std::unique_ptr<GlyphRasterizationImpl>> Glyphs;

		FontRasterizationImpl(class Font font, boost::qvm::vec<Density, 2> pixelDensity);
		~FontRasterizationImpl();
	};
}

#endif
