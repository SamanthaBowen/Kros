#ifndef Unicorn_Aux_X11_Shapes_Rectangle_hpp
#define Unicorn_Aux_X11_Shapes_Rectangle_hpp

#include "../Point.hpp"
#include "../Size.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Shapes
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
		// TODO: Read and Write

		// TODO: Rename to UpLeftCorner?
		Point Point;
		Size Size;
	};
}
}
}
}

#endif
