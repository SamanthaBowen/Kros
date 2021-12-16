#ifndef Kros_XrUi_Scenes_Fonts_detail_FreeTypeImpl_hpp
#define Kros_XrUi_Scenes_Fonts_detail_FreeTypeImpl_hpp

#include <freetype2/ft2build.h>
#include <freetype/freetype.h>

namespace Kros::XrUi::Scenes::Fonts::detail
{
	FT_Library GetFreeTypeLibrary();
}

#endif
