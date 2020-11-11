#ifndef Unicorn_Xr_Input_SkeletonOverlays_BoneOverlay_hpp
#define Unicorn_Xr_Input_SkeletonOverlays_BoneOverlay_hpp

#include "Unicorn/Xr/StylableEntity.hpp"
#include "Unicorn/Xr/detail/Parts/Cube.hpp"
#include "Unicorn/Xr/Input/Skeletons/Bone.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
}

namespace Unicorn::Xr::Input::SkeletonOverlays
{
	/*!
		\brief Entity to represent a skeleton Bone.
	*/
	class BoneOverlay :
		public StylableEntity
	{
		public:
			BoneOverlay(const Skeletons::Bone *bone);
			virtual ~BoneOverlay();
		protected:
			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			const Skeletons::Bone *mBone;
			std::unique_ptr<Xr::detail::Parts::Cube> mCube;

			boost::signals2::scoped_connection mSpaceRelationChangedConnection;
			boost::signals2::scoped_connection mLengthChangedConnection;

			void HandleMidpointSpaceRelationChanged
			(
				const Geometry::SpaceRelation &oldRelation,
				const Geometry::SpaceRelation &newRelation
			);

			void SetLength(Geometry::Length length);
	};
}

#endif
