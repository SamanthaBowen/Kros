#ifndef Unicorn_Xr_Tests_Navigator_PathSegment_hpp
#define Unicorn_Xr_Tests_Navigator_PathSegment_hpp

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
		class PathSegment :
			public MovableEntity
		{
			public:
				PathSegment(Geometry::Length length);
			private:
				std::shared_ptr<detail::Parts::Cube> mLine;
				std::shared_ptr<detail::Parts::IsoscelesTriangularPrism> mArrow;
		};
	}
}

#endif
