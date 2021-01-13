#ifndef Kros_Sdk_Simulator_VirtualRoom_hpp
#define Kros_Sdk_Simulator_VirtualRoom_hpp

#include <Kros/XrUi/MovableEntity.hpp>

namespace Kros::Sdk::Simulator
{
	//! \brief Represents a virtual environment as a background for the virtual environment.
	class VirtualRoom :
		public XrUi::MovableEntity
	{
		public:
			VirtualRoom(const XrUi::detail::Theme &theme);
	};
}

#endif
