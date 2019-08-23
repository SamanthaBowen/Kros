#include "FontFace.hpp"
#include "FontFaceImpl.hpp"

#include "FontFaceCollectionImpl.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Aux::Fonts;
using namespace Unicorn::Xr::detail::Fonts;

struct FreeTypeLibrary
{
	FT_Library Internal;

	FreeTypeLibrary();
	~FreeTypeLibrary();
};

FreeTypeLibrary::FreeTypeLibrary()
{
	const auto error = FT_Init_FreeType(&Internal);

	if (error)
		throw exception();
}

FreeTypeLibrary::~FreeTypeLibrary()
{
	const auto error = FT_Done_FreeType(Internal);

	if (error)
	{
		// TODO: Log and terminate?
	}
}

namespace
{
	FreeTypeLibrary sFreetypeLibrary;
}

FontFace::Impl::Impl(FontFaceCollection collection, size_t index) :
	Collection(move(collection)),
	Index(index),
	Harfbuzz(hb_face_create(Collection.mImpl->Harfbuzz, Index))
{
	const auto error =
		FT_New_Memory_Face
		(
			sFreetypeLibrary.Internal,
			Collection.mImpl->Data.data(),
			Collection.mImpl->Data.size(),
			Index,
			&Freetype
		);

	if (error)
		throw exception();

	Description.Family = Freetype->family_name;
	Description.Style = Freetype->style_name;
}

FontFace::Impl::~Impl()
{
	FT_Done_Face(Freetype);
	hb_face_destroy(Harfbuzz);
}

FontFace::FontFace(FontFaceCollection collection, size_t index) :
	mImpl(make_shared<Impl>(move(collection), index))
{
}

FontFace::~FontFace()
{
}

const FontFaceDescription &FontFace::GetFontDescription() const
{
	return mImpl->Description;
}

size_t FontFace::GetGlyphCount() const
{
	return mImpl->Freetype->num_glyphs;
}

size_t FontFace::GetGlyphIndexByCodepoint(char32_t codepoint) const
{
	return FT_Get_Char_Index(mImpl->Freetype, codepoint);
}

FontRasterization FontFace::Rasterize(Length size, vec<Density, 2> pixelDensity) const
{
	return FontRasterization(*this, size, pixelDensity);
}
