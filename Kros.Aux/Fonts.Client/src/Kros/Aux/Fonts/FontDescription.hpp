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

#ifndef Kros_Aux_Fonts_FontDescription_hpp
#define Kros_Aux_Fonts_FontDescription_hpp

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

#include "FontFaceDescription.hpp"

namespace Kros::Aux::Fonts
{
	struct FontDescription
	{
		FontFaceDescription Face;

		//! \brief Font height for horizontal text (this is not the same as line height).
		boost::units::quantity<boost::units::si::length> Size;
	};
}

#endif
