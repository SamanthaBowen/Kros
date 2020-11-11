#ifndef Unicorn_Xr_Input_SkeletonOverlays_SiteOverlay_hpp
#define Unicorn_Xr_Input_SkeletonOverlays_SiteOverlay_hpp

#include "Unicorn/Xr/StylableEntity.hpp"
#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/Input/Skeletons/Site.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
}

namespace Unicorn::Xr::Input::SkeletonOverlays
{
	/*!
		\brief Entity to represent a skeleton Site.
	*/
	class SiteOverlay :
		public StylableEntity
	{
		public:
			SiteOverlay(const Skeletons::Site *site);
			virtual ~SiteOverlay();
		protected:
			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			const Skeletons::Site *mSite;
			std::unique_ptr<Xr::detail::Parts::Cube> mCube;

			boost::signals2::scoped_connection mBendChangedConnection;
			boost::signals2::scoped_connection mSpaceRelationChangedConnection;

			void HandleBendChanged(const boost::qvm::quat<double> &oldBend, const boost::qvm::quat<double> &newBend);

			void HandleSpaceRelationChanged
			(
				const Geometry::SpaceRelation &oldRelation,
				const Geometry::SpaceRelation &newRelation
			);
	};
}

#endif
