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

#ifndef Kros_Aux_Graphics_Colors_Illuminants_hpp
#define Kros_Aux_Graphics_Colors_Illuminants_hpp

#include "CiexyY.hpp"

namespace Kros::Aux::Graphics::Colors
{
	/*
		Uses standards from
		http://www.color.org/ICC1V42.pdf
		https://www.w3.org/Graphics/Color/sRGB.html
	*/

	namespace Illuminants
	{
		//! \brief CIE Standard Illuminant D50
		constexpr CieXYZ D50 {0.9642, 1.0, 0.8249};

		//! \brief CIE Standard Illuminant D65
		constexpr CieXYZ D65 {0.9505, 1.0, 1.0890};
	};
}

#endif
