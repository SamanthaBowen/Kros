#ifndef Unicorn_Xr_Tests_Navigator_MiniPathSegment_hpp
#define Unicorn_Xr_Tests_Navigator_MiniPathSegment_hpp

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
		class MiniPathSegment :
			public MovableEntity
		{
			public:
				MiniPathSegment(Geometry::Length length);
			private:
				std::shared_ptr<detail::Parts::Cube> mLine;
				std::shared_ptr<detail::Parts::IsoscelesTriangularPrism> mArrow;
		};
	}
}

#endif
