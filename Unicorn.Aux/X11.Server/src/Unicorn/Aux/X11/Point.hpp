#ifndef Unicorn_Aux_X11_Point_hpp
#define Unicorn_Aux_X11_Point_hpp

#include <cstdint>

namespace Unicorn::Aux::X11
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
