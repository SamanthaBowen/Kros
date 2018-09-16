#ifndef Unicorn_Sdk_Simulator_Mockups_Navigator_PathSegment_hpp
#define Unicorn_Sdk_Simulator_Mockups_Navigator_PathSegment_hpp

#include <Unicorn/Xr/MovableEntity.hpp>

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
	class IsoscelesTriangularPrism;
}

namespace Unicorn::Sdk::Simulator::Mockups::Navigator
{
	class PathSegment :
		public Xr::MovableEntity
	{
		public:
			PathSegment(Xr::Geometry::Length length);
		private:
			std::shared_ptr<Xr::detail::Parts::Cube> mLine;
			std::shared_ptr<Xr::detail::Parts::IsoscelesTriangularPrism> mArrow;
	};
}

#endif
