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
		// TODO: Read and Write

		uint16_t Width;
		uint16_t Height;
	};
}

#endif
