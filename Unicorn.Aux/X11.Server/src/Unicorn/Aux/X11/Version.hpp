#ifndef Unicorn_Aux_X11_Version_hpp
#define Unicorn_Aux_X11_Version_hpp

#include <cstdint>

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	template <typename Mj, typename Mn>
	struct Version
	{
		Mj Major;
		Mn Minor;
	};

	// X11 Server version is almost always 11.0.
	using Version2s = Version<uint16_t, uint16_t>;

	using Version2i = Version<uint32_t, uint32_t>;
}
}
}

#endif
