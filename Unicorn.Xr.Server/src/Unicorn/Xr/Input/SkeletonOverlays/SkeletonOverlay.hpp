#ifndef Unicorn_Xr_Input_SkeletonOverlay_SkeletonOverlay_hpp
#define Unicorn_Xr_Input_SkeletonOverlay_SkeletonOverlay_hpp

#include <memory>
#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/Input/Skeletons/Skeleton.hpp"

namespace Unicorn::Xr::Input::SkeletonOverlays
{
	class SkeletonOverlay :
		public Entity
	{
		public:
			SkeletonOverlay(Skeletons::Skeleton *skeleton);
		protected:
			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;
		private:
			Skeletons::Skeleton *mSkeleton;

			boost::signals2::scoped_connection mSpaceRelationChangedConnection;

			void Add(Skeletons::Arm &arm);
			void Add(Skeletons::Bone &bone);
			void Add(Skeletons::Finger &finger);
			void Add(Skeletons::Hand &hand);
			void Add(Skeletons::Site &site);
			void Add(Skeletons::Thumb &thumb);

			void HandleSpaceRelationChanged
			(
				const std::optional<Pose> &oldRelation,
				const std::optional<Pose> &newRelation
			);
	};
}

#endif
