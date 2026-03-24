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

#ifndef Kros_Aux_Graphics_Colors_CiexyY_hpp
#define Kros_Aux_Graphics_Colors_CiexyY_hpp

namespace Kros::Aux::Graphics::Colors
{
	struct CieXYZ;

	//! \brief Represents a color space independent color encoded as CIE 1931 xyY.
	struct CiexyY
	{
		union
		{
			float xyY[3];
			struct
			{
				float x;
				float y;
				float Y;
			};
		};

		constexpr CiexyY(float x, float y, float Y) :
			x(x),
			y(y),
			Y(Y)
		{
		}

		constexpr CiexyY(const CieXYZ &other);

		constexpr operator CieXYZ() const;
	};
}

#include "CieXYZ.hpp"
#include "detail/xyY_XYZ.hpp"

#endif
