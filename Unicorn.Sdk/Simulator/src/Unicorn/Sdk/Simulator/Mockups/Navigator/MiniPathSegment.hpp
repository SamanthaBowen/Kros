#ifndef Unicorn_Sdk_Simulator_Mockups_Navigator_MiniPathSegment_hpp
#define Unicorn_Sdk_Simulator_Mockups_Navigator_MiniPathSegment_hpp

#include <Unicorn/Xr/MovableEntity.hpp>

#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/detail/Parts/IsoscelesTriangularPrism.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Navigator
{
	class MiniPathSegment :
		public Xr::MovableEntity
	{
		public:
			MiniPathSegment(Xr::Geometry::Length length);
		protected:
			virtual void HandleThemeChanged() override;
		private:
			std::unique_ptr<Xr::detail::Parts::Cube> mLine;
			std::unique_ptr<Xr::detail::Parts::IsoscelesTriangularPrism> mArrow;
	};
}

#endif
