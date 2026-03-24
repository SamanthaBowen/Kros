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

#include "OrbitMount.hpp"

#include "OrbitHandle.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::Sdk::Simulator::Mockups::Orbiting;

OrbitMount::OrbitMount(OrbitHandle *handle, vec<Length, 2> offset) :
	MovableEntity("Orbit Mount"),
	mHandle(handle),
	mOffset(offset),
	mInner(nullptr)
{
	SetSpecifiedIsPresented(false);
}

OrbitMount::~OrbitMount()
{
}

void OrbitMount::SetInnerEntity(Entity *innerEntity)
{
	if (mInner)
		RemoveChild(mInner);

	if (innerEntity)
		mInner = AddChild(innerEntity);
	else
		mInner = innerEntity;
}

void OrbitMount::HandleParentChanged(Entity *oldParent, Entity *newParent)
{
	if (newParent)
	{
		mHandlePoseInParentChangedConnection = mHandle->GetSpace().AddRelationChangedHandler(newParent->GetSpace(), bind(&OrbitMount::UpdatePose, this));
		UpdatePose();
	}
	else
	{
		mHandlePoseInParentChangedConnection.disconnect();
		SetSpecifiedIsPresented(false);
	}
}

void OrbitMount::UpdatePose()
{
	optional<Pose> handlePoseInParent;

	if (const auto parent = GetParent())
		handlePoseInParent = mHandle->GetSpace().GetRelationPose(parent->GetSpace());

	if (handlePoseInParent)
	{
		// We do not need to check radius change because radius change always implies new position relative to parent (which is always Orbit or a SpatialAnchor centered on Orbit).
		const auto radius = mHandle->mRadius;

		vec<Length, 3> mountPosition;
		XY(mountPosition) = mOffset;
		Z(mountPosition) =
			-sqrt
			(
				radius*radius -
				(X(mOffset)*X(mOffset) + Y(mOffset)*Y(mOffset))
			);
		
		const auto mountDirection = normalized(mountPosition);
		const auto mountOrientationAxis = cross(vec<double, 3> { 0, 0, -1 }, mountDirection);
		const auto mountOrientationDot = dot(vec<double, 3> { 0, 0, -1 }, mountDirection);
		const auto mountOrientationAngle = acos(clamp(mountOrientationDot, -1.0, 1.0));

		Z(mountPosition) += radius;

		Pose mountPose;

		if (mag_sqr(mountOrientationAxis) != 0)
			mountPose = Pose(mountPosition, rot_quat(mountOrientationAxis, mountOrientationAngle));
		else
			mountPose = Pose(mountPosition);

		SetPose(handlePoseInParent->OffsetBy(mountPose));
		SetSpecifiedIsPresented(true);
	}
	else
		SetSpecifiedIsPresented(false);
}
