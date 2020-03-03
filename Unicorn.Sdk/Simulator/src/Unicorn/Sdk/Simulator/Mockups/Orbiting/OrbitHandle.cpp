#include "OrbitHandle.hpp"

#include <Unicorn/Utils/Math/Constants.hpp>
#include <Unicorn/Xr/detail/Parts/Cube.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

#include "Orbit.hpp"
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
}

OrbitHandle::OrbitHandle(Orbit *orbit, Length radius, quantity<length> arcLength, size_t segmentCount) :
	mOrbit(orbit),
	mArcLength(arcLength)
{
	mSegmentsXZ.reserve(segmentCount);
	mSegmentsYZ.reserve(segmentCount);

	for (size_t i = 0; i < segmentCount; ++i)
	{
		mSegmentsXZ.push_back(AddChildUnowned(make_unique<Cube>()));
		mSegmentsYZ.push_back(AddChildUnowned(make_unique<Cube>()));
	}

	mTopCube = AddChildUnowned(make_unique<Cube>());
	mTopCube->SetSize(2*cm, 2*cm, 2*cm);

	SetRadius(radius);
}

OrbitHandle::~OrbitHandle()
{
}

Length OrbitHandle::GetThickness() const
{
	return 2*cm;
}

void OrbitHandle::SetRadius(Length radius)
{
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
	mTopCube->SetPose(0*cm, mArcLength/2, 0*cm);
}

void OrbitHandle::UpdateOrientation()
{
	const auto position = GetPosition();
	const auto orientation = GetOrientation();
	const vec<double, 3> orbitDirection = position/mag(position);
	const auto currentDirection = orientation * vec<double, 3> { 0, 0, -1 };

	const auto adjustmentAxis = cross(orbitDirection, currentDirection);
	const auto adjustmentAngle = acos(dot(orbitDirection, currentDirection));
	const auto adjustmentQuat = rot_quat(adjustmentAxis, adjustmentAngle);

	if (mag(adjustmentQuat) != 0)
		SetOrientation(inverse(normalized(adjustmentQuat)) * orientation);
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

	normal = track->GetSpace().GetRelationOrientation(GetParent()->GetSpace()).value() * normal;

	const auto position = GetPosition();
	const auto distance = dot(normal, position);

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

	const auto trackNormal = track->GetSpace().GetRelationOrientation(GetParent()->GetSpace()).value() * normal;

	const auto position = GetPosition();
	const auto distance = dot(trackNormal, position);

	SetPosition(position - distance*trackNormal);

	const auto orientation = GetOrientation();
	const auto handleNormal = orientation * normal;

	const auto orientationAdjustmentAxis = cross(trackNormal, handleNormal);
	const auto orientationAdjustmentAngle = acos(dot(trackNormal, handleNormal));
	const auto orientationAdjustmentQuat = rot_quat(orientationAdjustmentAxis, orientationAdjustmentAngle);

	if (mag(orientationAdjustmentQuat) != 0)
		SetOrientation(inverse(orientationAdjustmentQuat) * orientation);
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
			orientation = (inverse(*mGrabInitialGrabOrientation) * newPose->Orientation) * mGrabInitialOrientation;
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
