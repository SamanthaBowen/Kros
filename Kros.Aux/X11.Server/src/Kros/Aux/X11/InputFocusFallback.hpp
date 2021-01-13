#ifndef Kros_Aux_X11_InputFocusFallback_hpp
#define Kros_Aux_X11_InputFocusFallback_hpp

#include <cstdint>

namespace Kros::Aux::X11
{
	enum class InputFocusFallback :
		uint8_t
	{
		None			= 0,
		PointerRoot		= 1,
		Parent			= 2,
		FollowKeyboard	= 3,
	};
}

#endif
