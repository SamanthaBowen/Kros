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

#include "FontRasterization.hpp"
#include "detail/FontRasterizationImpl.hpp"

#include <freetype2/freetype/ftsizes.h>

#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

#include "detail/FontFaceImpl.hpp"
#include "detail/GlyphRasterizationImpl.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils;
using namespace Kros::Aux::Fonts;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes::Fonts;
using namespace Kros::XrUi::Scenes::Fonts::detail;

FontRasterizationImpl::FontRasterizationImpl(class Font font, boost::qvm::vec<Density, 2> pixelDensity) :
	Font(move(font)),
	PixelDensity(pixelDensity)
	//Harfbuzz(hb_font_create_sub_font(Font.mImpl->Harfbuzz))
{
	const auto error =
		FT_New_Size
		(
			Font.GetFace().mImpl->Freetype,
			&FreetypeSize
		);

	if (error)
		throw exception();

	const auto size = Font.GetSize();

	if (size.value() == 0.0)
		throw invalid_argument("0 is not a valid font size.");

	FT_Activate_Size(FreetypeSize);

	const FT_F26Dot6 sizeIn64thPoints = FT_F26Dot6(size / (pt/64.0));
	vec<FT_UInt, 2> pixelsPerInch;
	X(pixelsPerInch) = FT_UInt(X(PixelDensity) / (1.0/inch));
	Y(pixelsPerInch) = FT_UInt(Y(PixelDensity) / (1.0/inch));

	if (X(pixelsPerInch) == 0.0 or Y(pixelsPerInch) == 0.0)
		throw logic_error("Invalid Pixel Density");

	FT_Set_Char_Size
	(
		Font.GetFace().mImpl->Freetype,
		sizeIn64thPoints, sizeIn64thPoints,
		X(pixelsPerInch), Y(pixelsPerInch)
	);

	//vec<unsigned int, 2> pixelsPerEm;
	//X(pixelsPerEm) = (unsigned int)(X(PixelDensity) * size);
	//Y(pixelsPerEm) = (unsigned int)(Y(PixelDensity) * size);

	//hb_font_set_ppem(Harfbuzz, X(pixelsPerEm), Y(pixelsPerEm));
	// TODO: hb_font_set_scale(Harfbuzz, PlacementUnits/Em default= Face.UnitsPerEm)
}

FontRasterizationImpl::~FontRasterizationImpl()
{
	FT_Done_Size(FreetypeSize);
	FreetypeSize = nullptr;

	//hb_font_destroy(Harfbuzz);
}

FontRasterization::FontRasterization(const FontRasterization& rhs) :
	mImpl(rhs.mImpl)
{
}

FontRasterization::FontRasterization(FontRasterization&& rhs) :
	mImpl(move(rhs.mImpl))
{
}

FontRasterization::FontRasterization(Font font, boost::qvm::vec<Density, 2> pixelDensity) :
	mImpl(make_shared<FontRasterizationImpl>(move(font), pixelDensity))
{
}

FontRasterization::~FontRasterization()
{
}

Font FontRasterization::GetFont() const
{
	return mImpl->Font;
}

vec<FontRasterization::Density, 2> FontRasterization::GetPixelDensity() const
{
	return mImpl->PixelDensity;
}

BoxEdges2d<size_t> FontRasterization::GetMaxBoundingBoxInPixels() const
{
	BoxEdges2d<size_t> boundingBoxInPixels;
	const auto boundingBox = GetFont().GetMaxBoundingBox();
	const auto pixelDensity = GetPixelDensity();

	boundingBoxInPixels.Left = boundingBox.Left * X(pixelDensity);
	boundingBoxInPixels.Bottom = boundingBox.Bottom * Y(pixelDensity);
	boundingBoxInPixels.Right = boundingBox.Right * X(pixelDensity);
	boundingBoxInPixels.Top = boundingBox.Top * Y(pixelDensity);

	return boundingBoxInPixels;
}

size_t FontRasterization::GetGlyphCount() const
{
	return GetFont().GetGlyphCount();
}

GlyphRasterization FontRasterization::GetGlyph(size_t index) const
{
	GlyphRasterizationImpl* glyphImpl;
	const auto iter = mImpl->Glyphs.find(index);

	if (iter != mImpl->Glyphs.end())
		glyphImpl = iter->second.get();
	else
		glyphImpl = mImpl->Glyphs.emplace(index, make_unique<GlyphRasterizationImpl>(*this, index)).first->second.get();

	return GlyphRasterization(*this, index, glyphImpl);
}
