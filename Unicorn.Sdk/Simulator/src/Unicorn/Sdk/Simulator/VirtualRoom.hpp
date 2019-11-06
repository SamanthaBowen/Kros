#ifndef Unicorn_Sdk_Simulator_VirtualRoom_hpp
#define Unicorn_Sdk_Simulator_VirtualRoom_hpp

#include <Unicorn/Xr/MovableEntity.hpp>

namespace Unicorn::Sdk::Simulator
{
	class VirtualRoom :
		public Xr::MovableEntity
	{
		public:
			VirtualRoom(const Xr::detail::Theme &theme);
	};
}

#endif
