#ifndef Kros_Sdk_Simulator_Mockups_Navigator_TurnArrow_hpp
#define Kros_Sdk_Simulator_Mockups_Navigator_TurnArrow_hpp

#include <Kros/XrUi/MovableEntity.hpp>

#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Kros/XrUi/detail/Parts/IsoscelesTriangularPrism.hpp"

namespace Kros::Sdk::Simulator::Mockups::Navigator
{
	//! \brief Mockup geolocation navigation turn indicator visible in VR overlay.
	class TurnArrow :
		public XrUi::MovableEntity
	{
		public:
			TurnArrow();
		private:
			std::unique_ptr<XrUi::detail::Parts::IsoscelesTriangularPrism> mHead;
			std::unique_ptr<XrUi::detail::Parts::Cube> mTail;
	};
}

#endif
