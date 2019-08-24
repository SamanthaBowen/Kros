#include "FontRasterization.hpp"

#include <boost/qvm/vec_access.hpp>
#include <boost/units/systems/si/prefixes.hpp>

#include <freetype2/ft2build.h>
#include FT_FREETYPE_H
#include <freetype2/freetype/ftsizes.h>

#include <harfbuzz/hb.h>

#include <OgreHardwarePixelBuffer.h>
#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTexture.h>
#include <OgreTextureManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

#include "FontFaceImpl.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Aux::Fonts;
using namespace Unicorn::Xr::detail::Fonts;

struct FontRasterization::Impl
{
	FontFace Face;
	Length Size;
	vec<Density, 2> PixelDensity;

	hb_font_t *Harfbuzz;
	FT_Size FreetypeSize;

	shared_ptr<Ogre::Material> OgreMaterial;

	Impl(FontFace face, Length size, vec<Density, 2> pixelDensity);
	~Impl();
};

FontRasterization::Impl::Impl(FontFace face, Length size, vec<Density, 2> pixelDensity) :
	Face(move(face)),
	Size(size),
	PixelDensity(pixelDensity),
	Harfbuzz(hb_font_create(Face.mImpl->Harfbuzz))
{
	constexpr auto milli = 0.001;
	constexpr auto inch = 25.4 * milli * si::meters;	// The international inch, according to Wikipedia.
	constexpr auto point = inch/72.0;					// 72 points per inch.

	const auto error =
		FT_New_Size
		(
			Face.mImpl->Freetype,
			&FreetypeSize
		);

	if (error)
		throw exception();

	if (Size.value() == 0.0)
		throw invalid_argument("0 is not a valid font size.");

	FT_Activate_Size(FreetypeSize);

	const FT_F26Dot6 sizeIn64thPoints = FT_F26Dot6(Size / (point/64.0));
	vec<FT_UInt, 2> pixelsPerInch;
	X(pixelsPerInch) = FT_UInt(X(PixelDensity) / (1.0/inch));
	Y(pixelsPerInch) = FT_UInt(Y(PixelDensity) / (1.0/inch));

	if (X(pixelsPerInch) == 0.0 or Y(pixelsPerInch) == 0.0)
		throw logic_error("Invalid Pixel Density");

	FT_Set_Char_Size
	(
		Face.mImpl->Freetype,
		sizeIn64thPoints, sizeIn64thPoints,
		X(pixelsPerInch), Y(pixelsPerInch)
	);

	vec<unsigned int, 2> pixelsPerEm;
	X(pixelsPerEm) = (unsigned int)(X(PixelDensity) * Size);
	Y(pixelsPerEm) = (unsigned int)(Y(PixelDensity) * Size);

	hb_font_set_ptem(Harfbuzz, Size / point);
	hb_font_set_ppem(Harfbuzz, X(pixelsPerEm), Y(pixelsPerEm));
	// TODO: hb_font_set_scale(Harfbuzz, PlacementUnits/Em default= Face.UnitsPerEm)
}

FontRasterization::Impl::~Impl()
{
	FT_Done_Size(FreetypeSize);
	hb_font_destroy(Harfbuzz);
}

FontRasterization::FontRasterization(FontFace face, Length size, vec<Density, 2> pixelDensity) :
	mImpl(make_shared<Impl>(move(face), size, pixelDensity))
{
	InitializeOgre();
}

namespace
{
	void ThrowFreetypeError(FT_Error error)
	{
		switch (error)
		{
			case FT_Err_Ok:
				return;
			case FT_Err_Invalid_Argument:
				throw invalid_argument("FreeType");
			default:
				throw logic_error("Internal Unicorn Error: Unknown FreeType error.");
		}
	}
}

void FontRasterization::InitializeOgre()
{
	const auto glyphCount = GetFace().GetGlyphCount();
	const auto glyphMaxBoundingBox = GetMaxGlyphBoundingBoxInPixels();
	const auto glyphMaxSize = glyphMaxBoundingBox.GetSize();

	// TODO: Allow color emojis.

	// TODO: This is broken because texture that are too large don't seem to work at all.
	throw logic_error("Internal Unicorn Error: FontRasterization is not yet ready.");

	auto texture =
		Ogre::TextureManager::getSingleton().createManual
		(
			"Unicorn_Xr_Tex_" + std::to_string(uint64_t(mImpl.get())),
			//Theme::ResourceGroupName,
			Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
			Ogre::TEX_TYPE_2D,
			X(glyphMaxSize), glyphCount * Y(glyphMaxSize),
			0, // TODO: Ogre::MIP_DEFAULT,
			Ogre::PF_BYTE_A,
			//Ogre::PF_FLOAT32_RGBA,
			Ogre::TU_STATIC_WRITE_ONLY
		);

	auto pixelBuffer = texture->getBuffer();
	pixelBuffer->lock(Ogre::HardwareBuffer::HBL_DISCARD);
	const auto &pixelBox = pixelBuffer->getCurrentLock();

	if (!pixelBox.isConsecutive())
		throw logic_error("Pixel box not consecutive.");

	// TODO: Cast to pointer to pointer to Rgba struct when using RGBA.
	uint8_t *currentGlyphData = static_cast<uint8_t*>(pixelBox.data);
	const auto &ftFace = mImpl->Face.mImpl->Freetype;
	FT_Activate_Size(mImpl->FreetypeSize);

	for (size_t g = 0; g < glyphCount; ++g)
	{
		for (size_t i = 0; i < X(glyphMaxSize)*Y(glyphMaxSize); ++i)
		{
			// TODO: Fill with 100% transparency.
		}

		ThrowFreetypeError(FT_Load_Glyph(ftFace, g, FT_LOAD_RENDER));

		const auto &glyphSlot = ftFace->glyph;
		//const auto ySkip = glyphMaxBoundingBox.Top - glyphSlot->bitmap_top;
		//const auto xSkip = -(glyphMaxBoundingBox.Left - glyphSlot->bitmap_left);
		const size_t ySkip = 0;
		const size_t xSkip = 0;

		uint8_t *textureScanline = currentGlyphData + ySkip * X(glyphMaxSize);
		uint8_t *bitmapScanline = glyphSlot->bitmap.buffer;

		for (size_t row = 0; row < glyphSlot->bitmap.rows; ++row)
		{
			for (size_t x = xSkip; x != glyphSlot->bitmap.width; ++x)
			{
				// TODO: Copy from Bitmap to Texture
			}

			textureScanline += X(glyphMaxSize);
			bitmapScanline += glyphSlot->bitmap.pitch;
		}

		currentGlyphData += X(glyphMaxSize) * Y(glyphMaxSize);
	}

	pixelBuffer->unlock();

	mImpl->OgreMaterial =
		Ogre::MaterialManager::getSingleton().create
		(
			"Unicorn_Xr_Mat_" + std::to_string(uint64_t(mImpl.get())),
			//Theme::ResourceGroupName,
			Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME
		);
	auto p0 = mImpl->OgreMaterial->getTechnique(0)->getPass(0);

	p0->setVertexProgram("Text_v");
	p0->setFragmentProgram("Text_f");

	const auto tus = p0->createTextureUnitState();
	tus->setTextureFiltering(Ogre::TFO_NONE);
	tus->setTexture(move(texture));
}

FontRasterization::~FontRasterization()
{
}

const FontFace &FontRasterization::GetFace() const
{
	return mImpl->Face;
}

FontDescription FontRasterization::GetFontDescription() const
{
	return { mImpl->Face.GetFontDescription(), mImpl->Size };
}

Rectangle<FontRasterization::Length> FontRasterization::GetMaxGlyphBoundingBox() const
{
	const auto &faceFreetype = GetFace().mImpl->Freetype;
	const auto unitsPerEm = faceFreetype->units_per_EM;
	const auto &boundingBoxInUnits = faceFreetype->bbox;

	Rectangle<Length> boundingBox;

	boundingBox.Left = (double(boundingBoxInUnits.xMin) / unitsPerEm) * mImpl->Size;
	boundingBox.Bottom = (double(boundingBoxInUnits.yMin) / unitsPerEm) * mImpl->Size;
	boundingBox.Right = (double(boundingBoxInUnits.xMax) / unitsPerEm) * mImpl->Size;
	boundingBox.Top = (double(boundingBoxInUnits.yMax) / unitsPerEm) * mImpl->Size;

	return boundingBox;
}

Rectangle<size_t> FontRasterization::GetMaxGlyphBoundingBoxInPixels() const
{
	const auto maxGlyphBoundingBox = GetMaxGlyphBoundingBox();

	Rectangle<size_t> boundingBox;

	boundingBox.Left = maxGlyphBoundingBox.Left * X(mImpl->PixelDensity);
	boundingBox.Bottom = maxGlyphBoundingBox.Bottom * Y(mImpl->PixelDensity);
	boundingBox.Right = maxGlyphBoundingBox.Right * X(mImpl->PixelDensity);
	boundingBox.Top = maxGlyphBoundingBox.Top * Y(mImpl->PixelDensity);

	return boundingBox;
}

Glyph FontRasterization::GetGlyph(uint32_t glyphIndex) const
{
	const auto &faceFreetype = GetFace().mImpl->Freetype;

	if (const auto error = FT_Load_Glyph(faceFreetype, glyphIndex, FT_LOAD_NO_SCALE))
		throw exception();

	const auto &glyphSlot = faceFreetype->glyph;
	const auto unitsPerEm = faceFreetype->units_per_EM;
	const auto glyphCount = GetFace().GetGlyphCount();
	const auto maxBoundingBoxSize = GetMaxGlyphBoundingBox().GetSize();

	Glyph glyph;
	glyph.Index = glyphIndex;
	X(glyph.Size) = (double(glyphSlot->metrics.width) / unitsPerEm) * mImpl->Size;
	Y(glyph.Size) = (double(glyphSlot->metrics.height) / unitsPerEm) * mImpl->Size;
	X(glyph.HorizontalOffset) = -(double(glyphSlot->metrics.horiBearingX) / unitsPerEm) * mImpl->Size;
	Y(glyph.HorizontalOffset) = (double(glyphSlot->metrics.horiBearingY) / unitsPerEm) * mImpl->Size;
	// TODO: Support Vertical by checking FreeType font for Supports Vertical flags.
	glyph.TextureCoordinates.Top = double(glyphIndex - 1)/glyphCount;
	glyph.TextureCoordinates.Left = 0.0;

	glyph.TextureCoordinates.Bottom =
		glyph.TextureCoordinates.Top - (Y(glyph.Size)/Y(maxBoundingBoxSize))/glyphCount;

	glyph.TextureCoordinates.Right = X(glyph.Size)/X(maxBoundingBoxSize);

	return glyph;
}

Glyph FontRasterization::GetGlyphByCodepoint(char32_t codepoint) const
{
	return GetGlyph(GetFace().GetGlyphIndexByCodepoint(codepoint));
}

const shared_ptr<Ogre::Material> &FontRasterization::GetMaterial() const
{
	return mImpl->OgreMaterial;
}
