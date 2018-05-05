#ifndef Unicorn_Aux_X11_Version_hpp
#define Unicorn_Aux_X11_Version_hpp

#include <cstdint>

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	// Almost always 11.0.
	struct Version
	{
		uint16_t Major;
		uint16_t Minor;
	};
}
}
}

#endif
