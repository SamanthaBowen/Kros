#ifndef Unicorn_Xr_Tests_Navigator_TurnArrow_hpp
#define Unicorn_Xr_Tests_Navigator_TurnArrow_hpp

#include "Unicorn/Xr/MovableEntity.hpp"

namespace Unicorn::Xr
{
	namespace detail::Parts
	{
		class Cube;
		class IsoscelesTriangularPrism;
	}

	namespace Tests::Navigator
	{
		class TurnArrow :
			public MovableEntity
		{
			public:
				TurnArrow();
			private:
				std::shared_ptr<detail::Parts::IsoscelesTriangularPrism> mHead;
				std::shared_ptr<detail::Parts::Cube> mTail;
		};
	}
}

#endif
