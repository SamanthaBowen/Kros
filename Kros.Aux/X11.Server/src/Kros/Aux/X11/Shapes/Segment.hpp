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

#ifndef Kros_Aux_X11_Shapes_Segment_hpp
#define Kros_Aux_X11_Shapes_Segment_hpp

#include "../Point.hpp"

namespace Kros::Aux::X11::Shapes
{
	/*
		X11 Format
			point0 POINT
				x1 INT16
				y1 INT16
			point1 POINT
				x2 INT16
				y2 INT16
	*/
	struct Segment
	{
		Point Point0;
		Point Point1;
	};
}

#endif
