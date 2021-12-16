#ifndef Kros_XrUi_Scenes_Fonts_detail_FontFaceImpl_hpp
#define Kros_XrUi_Scenes_Fonts_detail_FontFaceImpl_hpp

#include <freetype2/ft2build.h>
#include <freetype/freetype.h>

#include "FontFaceCollectionImpl.hpp"

namespace Kros::XrUi::Scenes::Fonts::detail
{
	struct FontFaceImpl
	{
		std::shared_ptr<FontFaceCollectionImpl> Collection;

		Aux::Fonts::FontFaceDescription Description;
		double InternalUnitsPerEm;

		hb_face_t *Harfbuzz;
		FT_Face Freetype;

		FontFaceImpl(std::shared_ptr<FontFaceCollectionImpl> collection, size_t index);
	};
}

#endif
