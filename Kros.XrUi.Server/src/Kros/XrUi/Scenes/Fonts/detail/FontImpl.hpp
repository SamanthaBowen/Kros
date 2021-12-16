#ifndef Kros_XrUi_Scenes_Fonts_detail_FontImpl_hpp
#define Kros_XrUi_Scenes_Fonts_detail_FontImpl_hpp

#include <harfbuzz/hb.h>

#include "../FontFace.hpp"

namespace Kros::XrUi::Scenes::Fonts::detail
{
	struct FontImpl
	{
		using Length = boost::units::quantity<boost::units::si::length>;

		FontFace Face;
		Length Size;
		hb_font_t* Harfbuzz;

		FontImpl(FontFace face, Length size);
		~FontImpl();
	};
}

#endif
