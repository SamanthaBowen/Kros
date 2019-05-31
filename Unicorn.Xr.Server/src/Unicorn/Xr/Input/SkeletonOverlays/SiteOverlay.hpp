#ifndef Unicorn_Xr_Input_SkeletonOverlays_SiteOverlay_hpp
#define Unicorn_Xr_Input_SkeletonOverlays_SiteOverlay_hpp

#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/Input/Skeletons/Site.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
}

namespace Unicorn::Xr::Input::SkeletonOverlays
{
	class SiteOverlay :
		public Entity
	{
		public:
			SiteOverlay(Skeletons::Site *site);
			~SiteOverlay();
		private:
			Skeletons::Site *mSite;
			std::unique_ptr<Xr::detail::Parts::Cube> mCube;
	};
}

#endif
