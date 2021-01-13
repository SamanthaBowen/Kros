#ifndef Kros_XrUi_detail_Fonts_FontFaceImpl_hpp
#define Kros_XrUi_detail_Fonts_FontFaceImpl_hpp

#include <harfbuzz/hb.h>

#include <freetype2/ft2build.h>
#include FT_FREETYPE_H

#include "FontFaceCollection.hpp"

namespace Kros::XrUi::detail::Fonts
{
	struct FontFace::Impl
	{
		FontFaceCollection Collection;
		size_t Index;

		Aux::Fonts::FontFaceDescription Description;

		hb_face_t *Harfbuzz;
		FT_Face Freetype;

		Impl(FontFaceCollection collection, size_t index);
		~Impl();
	};
}

#endif
