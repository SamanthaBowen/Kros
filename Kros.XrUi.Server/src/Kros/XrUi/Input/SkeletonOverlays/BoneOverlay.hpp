/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
