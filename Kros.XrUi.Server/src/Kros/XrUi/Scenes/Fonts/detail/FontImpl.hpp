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
