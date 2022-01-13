#ifndef Kros_XrUi_Input_SkeletonOverlays_BoneOverlay_hpp
#define Kros_XrUi_Input_SkeletonOverlays_BoneOverlay_hpp

#include "Kros/XrUi/UiElement.hpp"
#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Kros/XrUi/Input/Skeletons/Bone.hpp"

namespace Kros::XrUi::detail::Parts
{
	class Cube;
}

namespace Kros::XrUi::Input::SkeletonOverlays
{
	//! \brief Entity to represent a skeleton Bone.
	class BoneOverlay :
		public UiElement
	{
		public:
			BoneOverlay(const Skeletons::Bone *bone);
			virtual ~BoneOverlay();
		protected:
			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			const Skeletons::Bone *mBone;
			std::unique_ptr<XrUi::detail::Parts::Cube> mCube;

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
