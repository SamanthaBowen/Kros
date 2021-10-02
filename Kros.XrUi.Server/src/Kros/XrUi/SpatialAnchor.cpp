#include "SpatialAnchor.hpp"

#include <Kros/Utils/Math/euler_angle.hpp>

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Math;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;

SpatialAnchor::SpatialAnchor(Space position, Space pitch, Space yaw, Space roll) :
	Entity("Spatial Anchor"),
	mInnerEntity(nullptr),
	mPositionAnchor(move(position)),
	mPitchAnchor(move(pitch)),
	mYawAnchor(move(yaw)),
	mRollAnchor(move(roll))
{
}

SpatialAnchor::SpatialAnchor(Space position, Space orientation) :
	SpatialAnchor(position, orientation, orientation, orientation)
{
}

void SpatialAnchor::SetPositionSpace(Geometry::Space positionSpace)
{
	mPositionAnchor = move(positionSpace);
	UpdateAnchoring();
}

void SpatialAnchor::SetOrientationSpace(Geometry::Space orientationSpace)
{
	mPitchAnchor = orientationSpace;
	mYawAnchor = orientationSpace;
	mRollAnchor = orientationSpace;
	UpdateAnchoring();
}

void SpatialAnchor::SetInnerEntity(Entity *innerEntity)
{
	if (mInnerEntity)
		RemoveChild(mInnerEntity);

	if (innerEntity)
		mInnerEntity = AddChild(innerEntity);
	else
		mInnerEntity = innerEntity;
}

void SpatialAnchor::SetInnerEntity(unique_ptr<Entity> innerEntity)
{
	SetInnerEntity(innerEntity.get());
	AddChild(move(innerEntity));
}

void SpatialAnchor::HandleParentChanged(Entity *oldParent, Entity *newParent)
{
	UpdateAnchoring();
}

void SpatialAnchor::UpdateAnchoring()
{
	if (const auto parent = GetParent())
	{
		mPositionAnchorRelationChanged =
			mPositionAnchor.AddRelationChangedHandler(parent->GetSpace(), bind(&SpatialAnchor::UpdatePose, this));

		if (mPitchAnchor != mPositionAnchor)
		{
			mPitchAnchorRelationChanged =
				mPitchAnchor.AddRelationChangedHandler(parent->GetSpace(), bind(&SpatialAnchor::UpdatePose, this));
		}
		else
			mPitchAnchorRelationChanged.disconnect();

		if
		(
			(mYawAnchor != mPositionAnchor) and
			(mYawAnchor != mPitchAnchor)
		)
		{
			mYawAnchorRelationChanged =
				mYawAnchor.AddRelationChangedHandler(parent->GetSpace(), bind(&SpatialAnchor::UpdatePose, this));
		}
		else
			mYawAnchorRelationChanged.disconnect();

		if
		(
			(mRollAnchor != mPositionAnchor) and
			(mRollAnchor != mPitchAnchor) and
			(mRollAnchor != mYawAnchor)
		)
		{
			mRollAnchorRelationChanged =
				mRollAnchor.AddRelationChangedHandler(parent->GetSpace(), bind(&SpatialAnchor::UpdatePose, this));
		}
		else
			mRollAnchorRelationChanged.disconnect();

		mParentSpace = parent->GetSpace();

		UpdatePose();
	}
	else
	{
		mPositionAnchorRelationChanged.disconnect();
		mPitchAnchorRelationChanged.disconnect();

		mParentSpace = Space();
	}
}

void SpatialAnchor::UpdatePose()
{
	const auto position = mPositionAnchor.RelativeTo(mParentSpace).Position.value_or(zero_vec<Pose::Length, 3>());
	const auto pitch = euler_angle(mPitchAnchor.RelativeTo(mParentSpace).Orientation.value_or(identity_quat<double>())).Pitch;
	const auto yaw = euler_angle(mYawAnchor.RelativeTo(mParentSpace).Orientation.value_or(identity_quat<double>())).Yaw;
	const auto roll = euler_angle(mRollAnchor.RelativeTo(mParentSpace).Orientation.value_or(identity_quat<double>())).Roll;

	euler_angle orientation;
	orientation.Pitch = pitch;
	orientation.Yaw = yaw;
	orientation.Roll = roll;

	SetPose(position, orientation);
}
