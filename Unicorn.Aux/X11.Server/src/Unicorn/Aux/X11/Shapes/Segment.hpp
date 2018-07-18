#ifndef Unicorn_Aux_X11_Shapes_Segment_hpp
#define Unicorn_Aux_X11_Shapes_Segment_hpp

#include "../Point.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Segment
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
		// TODO: Read and Write

		Point Point0;
		Point Point1;
	};
}
}
}
}

#endif
