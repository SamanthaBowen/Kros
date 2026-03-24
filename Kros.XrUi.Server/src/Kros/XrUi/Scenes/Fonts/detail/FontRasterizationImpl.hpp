/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
