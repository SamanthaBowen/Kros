#ifndef Unicorn_Aux_X11_Point_hpp
#define Unicorn_Aux_X11_Point_hpp

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	/*
		X11 Format
			x INT16
			y INT16
	*/
	struct Point
	{
		// TODO: Read and Write

		int16_t X;
		int16_t Y;
	};
}
}
}

#endif
