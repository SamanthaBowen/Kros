#ifndef Unicorn_Sdk_Simulator_Mockups_Navigator_TurnArrow_hpp
#define Unicorn_Sdk_Simulator_Mockups_Navigator_TurnArrow_hpp

#include <Unicorn/Xr/MovableEntity.hpp>

#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/detail/Parts/IsoscelesTriangularPrism.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Navigator
{
	class TurnArrow :
		public Xr::MovableEntity
	{
		public:
			TurnArrow();
		private:
			std::unique_ptr<Xr::detail::Parts::IsoscelesTriangularPrism> mHead;
			std::unique_ptr<Xr::detail::Parts::Cube> mTail;
	};
}

#endif
