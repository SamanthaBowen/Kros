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

#include "Font.hpp"

#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

#include "detail/FontFaceImpl.hpp"
#include "detail/FontImpl.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils;

using namespace Kros::Aux::Fonts;

using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes::Fonts;
using namespace Kros::XrUi::Scenes::Fonts::detail;

FontImpl::FontImpl(FontFace face, Length size) :
	Face(move(face)),
	Size(move(size)),
	Harfbuzz(hb_font_create(Face.mImpl->Harfbuzz))
{
	hb_font_set_ptem(Harfbuzz, size / pt);
}

FontImpl::~FontImpl()
{
	hb_font_destroy(Harfbuzz);
}

Font::Font() :
	mImpl(nullptr)
{
}

Font::Font(FontFace face, Length size) :
	mImpl(make_shared<FontImpl>(move(face), size))
{
}

Font::~Font()
{
}

FontDescription Font::GetDescription() const
{
	return FontDescription { GetFace().GetDescription(), GetSize() };
}

FontFace Font::GetFace() const
{
	return mImpl->Face;
}

Font::Length Font::GetSize() const
{
	return mImpl->Size;
}

BoxEdges2d<Font::Length> Font::GetMaxBoundingBox() const
{
	BoxEdges2d<Length> boundingBox;

	const auto size = GetSize();
	const auto& faceFreetype = GetFace().mImpl->Freetype;
	const auto unitsPerEm = faceFreetype->units_per_EM;
	const auto& boundingBoxInUnits = faceFreetype->bbox;

	boundingBox.Left = (double(boundingBoxInUnits.xMin) / unitsPerEm) * size;
	boundingBox.Bottom = (double(boundingBoxInUnits.yMin) / unitsPerEm) * size;
	boundingBox.Right = (double(boundingBoxInUnits.xMax) / unitsPerEm) * size;
	boundingBox.Top = (double(boundingBoxInUnits.yMax) / unitsPerEm) * size;

	return boundingBox;
}

Font::Density Font::GetInternalUnitDensity() const
{
	return GetFace().GetInternalUnitsPerEm() / GetSize();
}

uint32_t Font::GetGlyphCount() const
{
	return GetFace().GetGlyphCount();
}

Glyph Font::GetGlyph(uint32_t index) const
{
	return Glyph(*this, index);
}

FontRasterization Font::GetRasterization(vec<Density, 2> pixelDensity) const&
{
	return FontRasterization(*this, pixelDensity);
}

FontRasterization Font::GetRasterization(vec<Density, 2> pixelDensity) &&
{
	return FontRasterization(move(*this), pixelDensity);
}


FontRasterization Font::GetRasterization(Density pixelDensity) const&
{
	return GetRasterization({ pixelDensity, pixelDensity });
}

FontRasterization Font::GetRasterization(Density pixelDensity) &&
{
	return move(*this).GetRasterization({ pixelDensity, pixelDensity });
}
