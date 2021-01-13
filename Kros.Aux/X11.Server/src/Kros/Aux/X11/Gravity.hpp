#ifndef Kros_Aux_X11_Gravity_hpp
#define Kros_Aux_X11_Gravity_hpp

namespace Kros
{
namespace Aux
{
namespace X11
{
	enum class Gravity
	{
		None		= 0,
		NorthWest	= 1,
		North		= 2,
		NorthEast	= 3,
		West		= 4,
		Center		= 5,
		East		= 6,
		SouthWest	= 7,
		South		= 8,
		SouthEast	= 9,
		Static		= 10,
	};
}
}
}

#endif
