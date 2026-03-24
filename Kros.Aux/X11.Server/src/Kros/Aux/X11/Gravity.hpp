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

#ifndef Kros_Aux_X11_Gravity_hpp
#define Kros_Aux_X11_Gravity_hpp

namespace Kros
{
namespace Aux
{
namespace X11
{
	enum class Gravity
	{
		None		= 0,
		NorthWest	= 1,
		North		= 2,
		NorthEast	= 3,
		West		= 4,
		Center		= 5,
		East		= 6,
		SouthWest	= 7,
		South		= 8,
		SouthEast	= 9,
		Static		= 10,
	};
}
}
}

#endif
