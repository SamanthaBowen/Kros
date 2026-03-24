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

#ifndef Kros_Aux_X11_Point_hpp
#define Kros_Aux_X11_Point_hpp

#include <cstdint>

namespace Kros::Aux::X11
{
	/*
		X11 Format
			x INT16
			y INT16
	*/
	struct Point
	{
		Point();
		constexpr Point(int16_t x, int16_t y);

		int16_t X;
		int16_t Y;
	};

	inline Point::Point() :
		X(),
		Y()
	{
	}

	inline constexpr Point::Point(int16_t x, int16_t y) :
		X(x),
		Y(y)
	{
	}
}

#endif
