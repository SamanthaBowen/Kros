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

#include "Glyph.hpp"

#include "Font.hpp"
#include "detail/FontFaceImpl.hpp"
#include "detail/FontImpl.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::XrUi::Scenes::Fonts;

Glyph::Glyph(Font font, uint32_t index)
{
	const auto &faceFreetype = font.GetFace().mImpl->Freetype;
	//const auto &fontHarfbuzz = font.mImpl->Harfbuzz;

	if (const auto error = FT_Load_Glyph(faceFreetype, index, FT_LOAD_NO_SCALE))
		throw exception();

	const auto &glyphSlot = faceFreetype->glyph;
	const auto unitsPerEm = font.GetFace().GetInternalUnitsPerEm();
	const auto glyphCount = font.GetFace().GetGlyphCount();

	X(mSize) = (double(glyphSlot->metrics.width) / unitsPerEm) * font.GetSize();
	Y(mSize) = (double(glyphSlot->metrics.height) / unitsPerEm) * font.GetSize();
	X(mHorizontalBearing) = (double(glyphSlot->metrics.horiBearingX) / unitsPerEm) * font.GetSize();
	Y(mHorizontalBearing) = (double(glyphSlot->metrics.horiBearingY) / unitsPerEm) * font.GetSize();
	Y(mHorizontalBearing) -= Y(mSize);
	mHorizontalAdvance = (double(glyphSlot->metrics.horiAdvance) / unitsPerEm) * font.GetSize();
	// TODO: Support Vertical by checking FreeType font for Supports Vertical flags.

	/*
	hb_glyph_extents_t harfbuzzExtents;
	if (hb_font_get_glyph_extents(fontHarfbuzz, index, &harfbuzzExtents))
	{
		vec<int, 2> harfbuzzUnitsPerEm;
		hb_font_get_scale(fontHarfbuzz, &X(harfbuzzUnitsPerEm), &Y(harfbuzzUnitsPerEm));
		vec<decltype(1.0 / std::declval<Length>()), 2> harfbuzzUnitDensity;
		X(harfbuzzUnitDensity) = double(X(harfbuzzUnitsPerEm)) / font.GetSize();
		Y(harfbuzzUnitDensity) = double(Y(harfbuzzUnitsPerEm)) / font.GetSize();

		vec<Length, 2> sizeFromHarfbuzz;
		X(sizeFromHarfbuzz) = double(harfbuzzExtents.width) / X(harfbuzzUnitDensity);
		Y(sizeFromHarfbuzz) = -double(harfbuzzExtents.height) / Y(harfbuzzUnitDensity);

		if ((X(mSize) != X(sizeFromHarfbuzz)) or (Y(mSize) != Y(sizeFromHarfbuzz)))
		{
			cerr << "Size from FreeType ≠ from Harfbuzz" << endl;
			cerr << "\t" "FreeType: { " << X(mSize).value() << "m, " << Y(mSize).value() << "m }" << endl;
			cerr << "\t" "Harfbuzz: { " << X(sizeFromHarfbuzz).value() << "m, " << Y(sizeFromHarfbuzz).value() << "m }" << endl;
		}
	}
	*/
}

vec<Glyph::Length, 2> Glyph::GetSize() const
{
	return mSize;
}

vec<Glyph::Length, 2> Glyph::GetBearingForHorizontal() const
{
	return mHorizontalBearing;
}

Glyph::Length Glyph::GetHorizontalAdvance() const
{
	return mHorizontalAdvance;
}
