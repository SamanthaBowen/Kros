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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "SkeletonOverlay.hpp"

#include "BoneOverlay.hpp"
#include "SiteOverlay.hpp"

using namespace std;
using namespace std::placeholders;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input::Skeletons;
using namespace Kros::XrUi::Input::SkeletonOverlays;

SkeletonOverlay::SkeletonOverlay(const Skeleton *skeleton) :
	Entity("Skeleton Overlay"),
	mSkeleton(skeleton)
{
	Add(mSkeleton->LeftArm);
	Add(mSkeleton->RightArm);
}

void SkeletonOverlay::HandleParentChanged(Entity *oldParent, Entity *newParent)
{
	mSpaceRelationChangedConnection =
		mSkeleton->GetSpace().AddRelationChangedHandler
		(
			newParent->GetSpace(),
			bind(&SkeletonOverlay::HandleSpaceRelationChanged, this, _1, _2)
		);

	HandleSpaceRelationChanged(SpaceRelation::GetNoRelation(), mSkeleton->GetSpace().RelativeTo(newParent->GetSpace()));
}

Box SkeletonOverlay::GetGestureBoundingBox() const
{
	return
		Box
		(
			Pose(),
			0, 0, 0
		);
}

void SkeletonOverlay::HandleSpaceRelationChanged
(
	const SpaceRelation &oldRelation,
	const SpaceRelation &newRelation
)
{
	if (const auto newPose = newRelation.GetPose())
	{
		SetPose(*newPose);
		SetSpecifiedIsPresented(true);
	}
	else
		SetSpecifiedIsPresented(false);
}

void SkeletonOverlay::Add(const Arm &arm)
{
	// TODO: Add(arm.Shoulder);
	// TODO: Add(arm.UpperArm);
	Add(arm.Elbow);
	Add(arm.Forearm);
	Add(arm.Wrist);
	Add(arm.Hand);
}

void SkeletonOverlay::Add(const Bone &bone)
{
	AddChild(make_unique<BoneOverlay>(&bone));
}

void SkeletonOverlay::Add(const Finger &finger)
{
	Add(finger.Cmc);
	Add(finger.Metacarpal);
	Add(finger.Mcp);
	Add(finger.ProximalPhalanx);
	Add(finger.Pip);
	Add(finger.IntermediatePhalanx);
	Add(finger.Dip);
	Add(finger.DistalPhalanx);
	Add(finger.Tip);
}

void SkeletonOverlay::Add(const Hand &hand)
{
	// TODO: Add(hand.Carpus);
	Add(hand.Palm);
	Add(hand.Back);
	Add(hand.Thumb);
	Add(hand.FirstFinger);
	Add(hand.SecondFinger);
	Add(hand.ThirdFinger);
	Add(hand.ForthFinger);
}

void SkeletonOverlay::Add(const Skeletons::HandSurface &handSurface)
{
	// TODO: HandSurfaceOverlay?
	Add(handSurface.Center);
}

void SkeletonOverlay::Add(const Site &site)
{
	AddChild(make_unique<SiteOverlay>(&site));
}

void SkeletonOverlay::Add(const Thumb &thumb)
{
	Add(thumb.Cmc);
	Add(thumb.Metacarpal);
	Add(thumb.Mcp);
	Add(thumb.ProximalPhalanx);
	Add(thumb.Ip);
	Add(thumb.DistalPhalanx);
	Add(thumb.Tip);
}
