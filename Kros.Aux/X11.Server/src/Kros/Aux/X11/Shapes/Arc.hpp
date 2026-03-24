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

#ifndef Kros_Aux_X11_Shapes_Arc_hpp
#define Kros_Aux_X11_Shapes_Arc_hpp

#include <boost/units/make_scaled_unit.hpp>
#include <boost/units/quantity.hpp>
#include <boost/units/systems/angle/degrees.hpp>

#include "Rectangle.hpp"

namespace Kros::Aux::X11::Shapes
{
	using AngleUnit =
		boost::units::make_scaled_unit
		<
			boost::units::degree::plane_angle,
			boost::units::scale<64, boost::units::static_rational<-1>>
		>::type;

	using Angle = boost::units::quantity<AngleUnit, int16_t>;

	/*
		X11 Format
			rectangle RECTANGLE
				x INT16
				y INT16
				width CARD16
				height CARD16
			angle1 INT16
			angle2 INT16
	*/
	struct Arc
	{
		Rectangle Rectangle;
		Angle StartAngle;
		Angle Length;
	};
}

#endif
