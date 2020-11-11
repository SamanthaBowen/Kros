#ifndef Unicorn_Sdk_Simulator_VirtualRoom_hpp
#define Unicorn_Sdk_Simulator_VirtualRoom_hpp

#include <Unicorn/Xr/MovableEntity.hpp>

namespace Unicorn::Sdk::Simulator
{
	//! \brief Represents a virtual environment as a background for the virtual environment.
	class VirtualRoom :
		public Xr::MovableEntity
	{
		public:
			VirtualRoom(const Xr::detail::Theme &theme);
	};
}

#endif
