#ifndef Unicorn_Sdk_Simulator_Mockups_Navigator_PathSegment_hpp
#define Unicorn_Sdk_Simulator_Mockups_Navigator_PathSegment_hpp

#include <Unicorn/Xr/MovableEntity.hpp>

#include <Unicorn/Xr/detail/Parts/Cube.hpp>
#include <Unicorn/Xr/detail/Parts/IsoscelesTriangularPrism.hpp>

namespace Unicorn::Sdk::Simulator::Mockups::Navigator
{
	class PathSegment :
		public Xr::MovableEntity
	{
		public:
			PathSegment(Xr::Geometry::Length length);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			std::unique_ptr<Xr::detail::Parts::Cube> mLine;
			std::unique_ptr<Xr::detail::Parts::IsoscelesTriangularPrism> mArrow;
	};
}

#endif
