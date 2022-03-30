#ifndef Kros_XrUi_Input_SkeletonOverlay_SkeletonOverlay_hpp
#define Kros_XrUi_Input_SkeletonOverlay_SkeletonOverlay_hpp

#include <memory>
#include "Kros/XrUi/Entity.hpp"
#include "Kros/XrUi/Input/Skeletons/Skeleton.hpp"

namespace Kros::XrUi::Input::SkeletonOverlays
{
	//! \brief Entity to represent a Skeleton.
	class SkeletonOverlay :
		public Entity
	{
		public:
			SkeletonOverlay(const Skeletons::Skeleton *skeleton);
		protected:
			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;

			// HACK: This makes the gesture bounding box zero to reject all gestures.
			virtual Geometry::Box GetGestureBoundingBox() const override final;
		private:
			const Skeletons::Skeleton *mSkeleton;

			boost::signals2::scoped_connection mSpaceRelationChangedConnection;

			void Add(const Skeletons::Arm &arm);
			void Add(const Skeletons::Bone &bone);
			void Add(const Skeletons::Finger &finger);
			void Add(const Skeletons::Hand &hand);
			void Add(const Skeletons::HandSurface &handSurface);
			void Add(const Skeletons::Site &site);
			void Add(const Skeletons::Thumb &thumb);

			void HandleSpaceRelationChanged
			(
				const Geometry::SpaceRelation &oldRelation,
				const Geometry::SpaceRelation &newRelation
			);
	};
}

#endif
