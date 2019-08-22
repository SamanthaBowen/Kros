#ifndef Unicorn_Aux_Fonts_FontFaceDescription_hpp
#define Unicorn_Aux_Fonts_FontFaceDescription_hpp

#include <Unicorn/Utils/Text/utf.hpp>

namespace Unicorn::Aux::Fonts
{
	struct FontFaceDescription
	{
		Utils::Text::utf8 Family;

		// TODO: FontStyleDescription
		Utils::Text::utf8 Style;
	};
}

#endif
