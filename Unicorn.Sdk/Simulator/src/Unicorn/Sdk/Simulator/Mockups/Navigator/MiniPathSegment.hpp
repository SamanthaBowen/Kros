#ifndef Unicorn_Sdk_Simulator_Mockups_Navigator_MiniPathSegment_hpp
#define Unicorn_Sdk_Simulator_Mockups_Navigator_MiniPathSegment_hpp

#include <Unicorn/Xr/MovableEntity.hpp>

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
	class IsoscelesTriangularPrism;
}

namespace Unicorn::Sdk::Simulator::Mockups::Navigator
{
	class MiniPathSegment :
		public Xr::MovableEntity
	{
		public:
			MiniPathSegment(Xr::Geometry::Length length);
		private:
			std::shared_ptr<Xr::detail::Parts::Cube> mLine;
			std::shared_ptr<Xr::detail::Parts::IsoscelesTriangularPrism> mArrow;
	};
}

#endif
