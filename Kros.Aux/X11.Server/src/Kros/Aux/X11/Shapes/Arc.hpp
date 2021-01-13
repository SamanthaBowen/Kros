#ifndef Unicorn_Aux_X11_Shapes_Arc_hpp
#define Unicorn_Aux_X11_Shapes_Arc_hpp

#include <boost/units/make_scaled_unit.hpp>
#include <boost/units/quantity.hpp>
#include <boost/units/systems/angle/degrees.hpp>

#include "Rectangle.hpp"

namespace Unicorn::Aux::X11::Shapes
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
