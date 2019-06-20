#ifndef Unicorn_Xr_Input_Skeletons_Site_hpp
#define Unicorn_Xr_Input_Skeletons_Site_hpp

#include <memory>
#include <Unicorn/Aux/Input/State.hpp>
#include "Unicorn/Xr/Geometry/SpaceOrigin.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	class Bone;
	class Skeleton;

	class Site
	{
		friend Bone;
		friend Skeleton;

		public:
			Site();
			virtual ~Site() = default;

			Geometry::Space GetSpace() const;
			std::shared_ptr<Geometry::SpaceOrigin> GetSpaceOrigin();
		private:
			std::shared_ptr<Geometry::SpaceOrigin> mSpaceOrigin;
	};
}

#endif
