#include "OrbitHandle.hpp"

#include <Unicorn/Utils/Math/Constants.hpp>
#include <Unicorn/Xr/detail/Parts/Cube.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

#include "Orbit.hpp"
#include "OrbitMount.hpp"
#include "OrbitTrack.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace boost::units::si;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Sdk::Simulator::Mockups::Orbiting;

namespace
{
	quat<double> GetQuatTowards(const vec<double, 3> &direction)
	{
		if (mag_sqr(direction) == 0)
			return identity_quat<double>();
		else
		{
			const auto dirNormalized = normalized(direction);

			quat<double> orientation;

			const auto &crossed = cross(vec<double, 3>{ 1, 0, 0 }, dirNormalized);
			X(orientation) = X(crossed);
			Y(orientation) = Y(crossed);
			Z(orientation) = Z(crossed);
			S(orientation) = sqrt(mag_sqr(dirNormalized)) + X(dirNormalized);

			normalize(orientation);
			return orientation;
		}
	}

	quat<double> GetQuatTowards(const vec<Length, 3> &direction)
	{
		return GetQuatTowards(vec<double, 3>(direction / si::meters));
	}

	vec<Length, 3> GetTrackOffset(AxisPlane plane, Length offset, Length radius)
	{
		const auto angle = asin(offset/radius);

		switch (plane)
		{
			case AxisPlane::XZ:
				return { 0, sin(angle)*radius, (1 - cos(angle))*radius };
			case AxisPlane::YZ:
				return { sin(angle)*radius, 0, (1 - cos(angle))*radius };
		}
	}
}

OrbitHandle::OrbitHandle
(
	Orbit *orbit, Length radius, Length arcLength, size_t segmentCount,
	vec<Length, 2> mountOffset
) :
	Widget("Orbit Handle"),
	mOrbit(orbit),
	mArcLength(arcLength),
	mMountOffset(mountOffset),
	mMount(AddChildUnowned(make_unique<OrbitMount>()))
{
	mSegmentsXZ.reserve(segmentCount);
	mSegmentsYZ.reserve(segmentCount);

	for (size_t i = 0; i < segmentCount; ++i)
	{
		mSegmentsXZ.push_back(AddChildUnowned(make_unique<Cube>()));
		mSegmentsYZ.push_back(AddChildUnowned(make_unique<Cube>()));
	}

	/*
	mTopCube = make_unique<Cube>();
	mTopCube->SetPose(Pose());
	mTopCube->SetSize(2*cm, 2*cm, 2*cm);
	mMount->SetInnerEntity(mTopCube.get());
	*/

	SetRadius(radius);
}

OrbitHandle::~OrbitHandle()
{
}

Length OrbitHandle::GetThickness() const
{
	return 1*cm;
}

void OrbitHandle::SetRadius(Length radius)
{
	mRadius = radius;

	const auto segmentCount = mSegmentsXZ.size();
	const auto arc = mArcLength / radius;
	const auto segmentAngle = arc.value()/segmentCount;
	double nextAngle = -arc.value()/2;

	const vec<Length, 3> centeringOffset = { Length::from_value(0), Length::from_value(0), radius };

	vec<Length, 3> previousPosXZ = { -sin(nextAngle) * radius, Length::from_value(0), -cos(nextAngle) * radius };
	vec<Length, 3> previousPosYZ = { Length::from_value(0), sin(nextAngle) * radius, -cos(nextAngle) * radius };

	nextAngle += segmentAngle;

	const auto thickness = GetThickness();

	for (size_t i = 0; i < segmentCount; ++i)
	{
		vec<Length, 3> nextPosXZ = { -sin(nextAngle) * radius, Length::from_value(0), -cos(nextAngle) * radius };
		vec<Length, 3> nextPosYZ = { Length::from_value(0), sin(nextAngle) * radius, -cos(nextAngle) * radius };

		{
			const vec<Length, 3> midPos = (previousPosXZ + nextPosXZ) / 2;
			const auto displacement = nextPosXZ - previousPosXZ;
			const auto len = mag(displacement);
			mSegmentsXZ[i]->SetSize(len, thickness, thickness);
			mSegmentsXZ[i]->SetPose(midPos + centeringOffset, GetQuatTowards(displacement));
		}

		{
			const vec<Length, 3> midPos = (previousPosYZ + nextPosYZ) / 2;
			const auto displacement = nextPosYZ - previousPosYZ;
			const auto len = mag(displacement);
			mSegmentsYZ[i]->SetSize(len, thickness, thickness);
			mSegmentsYZ[i]->SetPose(midPos + centeringOffset, GetQuatTowards(displacement));
		}

		previousPosXZ = nextPosXZ;
		previousPosYZ = nextPosYZ;
		nextAngle += segmentAngle;
	}

	SetSize(mArcLength, mArcLength, thickness);

	vec<Length, 3> mountPosition;
	XY(mountPosition) = mMountOffset;
	Z(mountPosition) =
		-sqrt
		(
			mRadius*mRadius -
			(X(mMountOffset)*X(mMountOffset) + Y(mMountOffset)*Y(mMountOffset))
		);
	
	const auto mountDirection = normalized(mountPosition);
	const auto mountOrientationAxis = cross(vec<double, 3> { 0, 0, -1 }, mountDirection);
	const auto mountOrientationDot = dot(vec<double, 3> { 0, 0, -1 }, mountDirection);
	const auto mountOrientationAngle = acos(clamp(mountOrientationDot, -1.0, 1.0));

	Z(mountPosition) += mRadius;

	if (mag_sqr(mountOrientationAxis) != 0)
		mMount->SetPose(mountPosition, rot_quat(mountOrientationAxis, mountOrientationAngle));
	else
		mMount->SetPose(mountPosition);
}

void OrbitHandle::UpdateOrientation()
{
	const auto position = GetPosition();
	const auto orientation = GetOrientation();
	const vec<double, 3> orbitDirection = normalized(position);
	const auto currentDirection = normalized(orientation * vec<double, 3> { 0, 0, -1 });
	const auto adjustmentAxis = cross(currentDirection, orbitDirection);

	if (mag_sqr(adjustmentAxis) != 0)
	{
		const auto dotResult = dot(currentDirection, orbitDirection);
		// Clamp to prevent acos from return a not-a-number (NaN).
		const auto adjustmentAngle = acos(clamp(dotResult, -1.0, 1.0));
		const auto adjustmentQuat = rot_quat(adjustmentAxis, adjustmentAngle);

		if (mag_sqr(adjustmentQuat) != 0)
			SetOrientation(normalized(adjustmentQuat * orientation));
	}
}

bool OrbitHandle::GetIntersectsTrack(OrbitTrack *track)
{
	vec<double, 3> normal;

	switch (track->mPlane)
	{
		case AxisPlane::XZ:
			normal = { 0, 1, 0 };
			break;
		case AxisPlane::YZ:
			normal = { 1, 0, 0 };
			break;
	}

	const auto trackNormal = track->GetSpace().GetRelationOrientation(GetParent()->GetSpace()).value() * normal;

	const auto position = GetPosition();
	const auto distance = dot(trackNormal, position) - track->mOffset;

	return abs(distance) < GetThickness() + track->GetThickness();
}

void OrbitHandle::SnapToTrack(OrbitTrack *track)
{
	vec<double, 3> normal;

	switch (track->mPlane)
	{
		case AxisPlane::XZ:
			normal = { 0, 1, 0 };
			break;
		case AxisPlane::YZ:
			normal = { 1, 0, 0 };
			break;
	}

	const auto trackOrientation = track->GetSpace().GetRelationOrientation(GetParent()->GetSpace()).value();
	const auto trackNormal = trackOrientation * normal;

	const auto oldPosition = GetPosition();
	const auto distance = dot(trackNormal, oldPosition) - track->mOffset;
	const auto trackOffset = trackOrientation * GetTrackOffset(track->mPlane, track->mOffset, mRadius);

	vec<Length, 3> newPosition = oldPosition - dot(trackNormal, oldPosition)*trackNormal;
	newPosition = normalized(newPosition) * mRadius;
	newPosition += trackOffset;

	SetPosition(newPosition);
	UpdateOrientation();

	const auto orientation = GetOrientation();
	const auto handleNormal = orientation * normal;
	const vec<double, 3> direction = normalized(newPosition);
	const auto directionTrackNormalCross = cross(direction, trackNormal);
	if (mag_sqr(directionTrackNormalCross) != 0)
	{
		const auto trackOffsetNormal = normalized(cross(directionTrackNormalCross, direction));
		const vec<double, 3> orientationAdjustmentAxis = cross(handleNormal, trackOffsetNormal);
		if (mag_sqr(orientationAdjustmentAxis) != 0)
		{
			const auto dotResult = dot(handleNormal, trackOffsetNormal);
			// Clamp to prevent acos from return a not-a-number (NaN).
			const auto orientationAdjustmentAngle = acos(clamp(dotResult, -1.0, 1.0));
			const auto orientationAdjustmentQuat = rot_quat(orientationAdjustmentAxis, orientationAdjustmentAngle);

			if (mag_sqr(orientationAdjustmentQuat) != 0)
				SetOrientation(normalized(orientationAdjustmentQuat * orientation));
		}
	}
}

bool OrbitHandle::GetGrabTargetable() const
{
	return true;
}

void OrbitHandle::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	for (const auto &segment : mSegmentsXZ)
		segment->SetMaterial(newStyle.Model.Material);

	for (const auto &segment : mSegmentsYZ)
		segment->SetMaterial(newStyle.Model.Material);
}

void OrbitHandle::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	const auto parentSpace = GetParent()->GetSpace();

	mGrabInitialOrientation = GetOrientation();
	
	if (const auto grabPose = grab->GetPoseRelativeTo(parentSpace))
		mGrabInitialGrabOrientation = grabPose->Orientation;
	else
		mGrabInitialGrabOrientation = nullopt;

	mGrabMovedConnection =
		grab->AddPoseChangedHandler
		(
			parentSpace,
			bind(&OrbitHandle::HandleGrabMoved, this, grab, _2)
		);

	mOrbit->AddHandleGrab();
}

void OrbitHandle::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	mGrabMovedConnection.disconnect();

	bool snapToWorldXz = GetIntersectsTrack(mOrbit->mTrackWorldXz);
	bool snapToViewerXz = GetIntersectsTrack(mOrbit->mTrackViewerXz);
	bool snapToViewerYz = GetIntersectsTrack(mOrbit->mTrackViewerYz);

	if (snapToViewerXz)
		SnapToTrack(mOrbit->mTrackViewerXz);
	if (snapToViewerYz)
		SnapToTrack(mOrbit->mTrackViewerYz);
	if (snapToWorldXz)
		SnapToTrack(mOrbit->mTrackWorldXz);

	mOrbit->RemoveHandleGrab();
}

void OrbitHandle::HandleGrabMoved(const shared_ptr<Grab> &grab, const optional<Pose> &newPose)
{
	vec<Length, 3> position;

	if (newPose)
		position = newPose->Position;
	else
		position = zero_vec<Length, 3>();

	quat<double> orientation;

	if (newPose)
	{
		if (mGrabInitialGrabOrientation)
			orientation = (newPose->Orientation * inverse(*mGrabInitialGrabOrientation)) * mGrabInitialOrientation;
		else
		{
			mGrabInitialGrabOrientation = newPose->Orientation;
			orientation = mGrabInitialOrientation;
		}
	}
	else
		orientation = mGrabInitialOrientation;

	SetPose(position, orientation);
	mOrbit->SetRadius(mag(position));

	UpdateOrientation();
}
