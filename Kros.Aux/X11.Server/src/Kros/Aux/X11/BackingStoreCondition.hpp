#ifndef Unicorn_Aux_X11_BackingStoreCondition_hpp
#define Unicorn_Aux_X11_BackingStoreCondition_hpp

#include <cstdint>

namespace Unicorn::Aux::X11
{
	enum class BackingStoreCondition :
		uint8_t
	{
		Never		= 0,
		WhenMapped	= 1,
		Always		= 2,
	};
}

#endif
