#ifndef Unicorn_Xr_Input_Skeletons_Site_hpp
#define Unicorn_Xr_Input_Skeletons_Site_hpp

#include <memory>
#include <Unicorn/Aux/Input/State.hpp>
#include "Unicorn/Xr/Geometry/SpaceOrigin.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	class Skeleton;

	class Site
	{
		friend Skeleton;

		public:
			Geometry::Space GetSpace() const;
		private:
			std::shared_ptr<Geometry::SpaceOrigin> mSpaceOrigin;

			void SetCurrentSpace(Geometry::Space space);
	};
}

#endif
