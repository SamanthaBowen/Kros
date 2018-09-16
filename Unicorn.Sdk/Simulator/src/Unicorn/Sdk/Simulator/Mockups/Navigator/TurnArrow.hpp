#ifndef Unicorn_Sdk_Simulator_Mockups_Navigator_TurnArrow_hpp
#define Unicorn_Sdk_Simulator_Mockups_Navigator_TurnArrow_hpp

#include <Unicorn/Xr/MovableEntity.hpp>

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
	class IsoscelesTriangularPrism;
}

namespace Unicorn::Sdk::Simulator::Mockups::Navigator
{
	class TurnArrow :
		public Xr::MovableEntity
	{
		public:
			TurnArrow();
		private:
			std::shared_ptr<Xr::detail::Parts::IsoscelesTriangularPrism> mHead;
			std::shared_ptr<Xr::detail::Parts::Cube> mTail;
	};
}

#endif
