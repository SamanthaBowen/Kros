#ifndef Unicorn_Aux_X11_InputFocusFallback_hpp
#define Unicorn_Aux_X11_InputFocusFallback_hpp

#include <cstdint>

namespace Unicorn::Aux::X11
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
