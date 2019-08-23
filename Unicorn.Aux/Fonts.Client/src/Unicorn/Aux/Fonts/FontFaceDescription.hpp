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

		bool operator ==(const FontFaceDescription &rhs) const;
		bool operator !=(const FontFaceDescription &rhs) const;
	};

	inline std::string to_string(const FontFaceDescription &obj)
	{
		return obj.Family + ", " + obj.Style;
	}

	inline bool FontFaceDescription::operator ==(const FontFaceDescription &rhs) const
	{
		return (Family == rhs.Family) and (Style == rhs.Style);
	}

	inline bool FontFaceDescription::operator !=(const FontFaceDescription &rhs) const
	{
		return !(*this == rhs);
	}
}

#endif
