#include "FontFace.hpp"
#include "detail/FontFaceImpl.hpp"

#include "detail/FontFaceCollectionImpl.hpp"
#include "detail/FreeTypeImpl.hpp"

using namespace std;
using namespace Kros::Aux::Fonts;
using namespace Kros::XrUi::Scenes::Fonts;
using namespace Kros::XrUi::Scenes::Fonts::detail;

FontFaceImpl::FontFaceImpl(shared_ptr<FontFaceCollectionImpl> collection, size_t index) :
	Collection(move(collection)),
	Harfbuzz(hb_face_create(Collection->Harfbuzz, index))
{
	const auto error =
		FT_New_Memory_Face
		(
			GetFreeTypeLibrary(),
			Collection->Data.data(),
			Collection->Data.size(),
			index,
			&Freetype
		);

	if (error)
		throw exception();

	Description.Family = Freetype->family_name;
	Description.Style = Freetype->style_name;
	InternalUnitsPerEm = Freetype->units_per_EM;
}

FontFace::FontFace(shared_ptr<FontFaceImpl> impl) :
	mImpl(move(impl))
{
}

const FontFaceDescription& FontFace::GetDescription() const
{
	return mImpl->Description;
}

double FontFace::GetInternalUnitsPerEm() const
{
	return mImpl->InternalUnitsPerEm;
}

size_t FontFace::GetGlyphCount() const
{
	return mImpl->Freetype->num_glyphs;
}
