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

#ifndef Kros_Aux_X11_Shapes_Rectangle_hpp
#define Kros_Aux_X11_Shapes_Rectangle_hpp

#include "../Point.hpp"
#include "../Size.hpp"

namespace Kros::Aux::X11::Shapes
{
	/*
		X11 Format
			point POINT
				x INT16
				y INT16
			size SIZE
				width CARD16
				height CARD16
	*/
	struct Rectangle
	{
		// TODO: Rename to UpLeftCorner?
		Point Point;
		Size Size;
	};
}

#endif
