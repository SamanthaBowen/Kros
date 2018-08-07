#ifndef Unicorn_Aux_X11_Size_hpp
#define Unicorn_Aux_X11_Size_hpp

#include <cstdint>

namespace Unicorn::Aux::X11
{
	/*
		X11 Format
			x CARD16
			y CARD16
	*/
	struct Size
	{
		uint16_t Width;
		uint16_t Height;

		Size();
		constexpr Size(uint16_t width, uint16_t height);
	};

	inline Size::Size() :
		Width(),
		Height()
	{
	}

	inline constexpr Size::Size(uint16_t width, uint16_t height) :
		Width(width),
		Height(height)
	{
	}
}

#endif
