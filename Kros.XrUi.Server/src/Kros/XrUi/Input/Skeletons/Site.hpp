#ifndef Kros_XrUi_Input_Skeletons_Site_hpp
#define Kros_XrUi_Input_Skeletons_Site_hpp

#include <memory>
#include "Kros/XrUi/Geometry/SpaceOrigin.hpp"

namespace Kros::XrUi::Input::Skeletons
{
	class Bone;
	class Skeleton;

	//! \brief Represents a site, which can either be a Joint or an EndSite, of a Skeleton.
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
