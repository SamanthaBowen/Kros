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

#ifndef Kros_Aux_Fonts_FontFaceDescription_hpp
#define Kros_Aux_Fonts_FontFaceDescription_hpp

#include <Kros/Utils/Text/utf.hpp>

namespace Kros::Aux::Fonts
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
