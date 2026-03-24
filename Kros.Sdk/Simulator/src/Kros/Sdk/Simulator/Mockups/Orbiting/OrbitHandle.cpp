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

#include "OrbitHandle.hpp"

#include <Kros/Utils/Math/Constants.hpp>
#include <Kros/XrUi/detail/Parts/Cube.hpp>
#include <Kros/XrUi/detail/Parts/IsoscelesTriangularPrism.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>

#include "Orbit.hpp"
#include "OrbitMount.hpp"
#include "OrbitTrack.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;
using namespace boost::units::si;

using namespace Kros::Utils::Math;
using namespace Kros::XrUi;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;
using namespace Kros::Sdk::Simulator::Mockups::Orbiting;

namespace
{
	quat<double> GetQuatTowards(vec<double, 3> direction)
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

	quat<double> GetQuatTowards(vec<Length, 3> direction)
	{
		return GetQuatTowards(vec<double, 3>(direction / si::meters));
	}
}

OrbitHandle::OrbitHandle
(
	Orbit *orbit,
	Length minimumRadius, Length maximumRadius,
	Length radius, Length arcLength, size_t segmentCount
) :
	Widget("Orbit Handle"),
	mOrbit(orbit),
	mRadiusMin(minimumRadius),
	mRadiusMax(maximumRadius),
	mArcLength(arcLength)
{
	mSegmentsXZ.reserve(segmentCount);
	mSegmentsYZ.reserve(segmentCount);

	for (size_t i = 0; i < segmentCount; ++i)
	{
		mSegmentsXZ.push_back(AddChildUnowned(make_unique<Cube>()));
		mSegmentsYZ.push_back(AddChildUnowned(make_unique<Cube>()));
	}

	mSegmentEndLeft = AddChildUnowned(make_unique<IsoscelesTriangularPrism>());
	mSegmentEndRight = AddChildUnowned(make_unique<IsoscelesTriangularPrism>());
	mSegmentEndBottom = AddChildUnowned(make_unique<IsoscelesTriangularPrism>());
	mSegmentEndTop = AddChildUnowned(make_unique<IsoscelesTriangularPrism>());

	SetRadius(radius);
}

OrbitHandle::~OrbitHandle()
{
}

Length OrbitHandle::GetThickness() const
{
	return 1*cm;
}

Length OrbitHandle::GetDepth() const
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

	vec<Length, 3> previousPosXZ = { sin(nextAngle) * radius, Length::from_value(0), -cos(nextAngle) * radius };
	vec<Length, 3> previousPosYZ = { Length::from_value(0), sin(nextAngle) * radius, -cos(nextAngle) * radius };

	nextAngle += segmentAngle;

	const auto thickness = GetThickness();
	const auto depth = GetDepth();

	{
		vec<Length, 3> nextPosXZ = { sin(nextAngle) * radius, Length::from_value(0), -cos(nextAngle) * radius };
		vec<Length, 3> nextPosYZ = { Length::from_value(0), sin(nextAngle) * radius, -cos(nextAngle) * radius };

		{
			const auto displacement = nextPosXZ - previousPosXZ;
			mSegmentEndLeft->SetSize({ 2 * thickness, 2 * thickness, depth });
			mSegmentEndLeft->SetPose(previousPosXZ + centeringOffset, GetQuatTowards(displacement) * quat<double>(rotz_quat(quarter_tau)));
		}

		{
			const auto displacement = nextPosYZ - previousPosYZ;
			mSegmentEndBottom->SetSize({ 2 * thickness, 2 * thickness, depth });
			mSegmentEndBottom->SetPose(previousPosYZ + centeringOffset, GetQuatTowards(displacement) * quat<double>(rotz_quat(quarter_tau)));
		}
	}

	for (size_t i = 0; i < segmentCount; ++i)
	{
		vec<Length, 3> nextPosXZ = { sin(nextAngle) * radius, Length::from_value(0), -cos(nextAngle) * radius };
		vec<Length, 3> nextPosYZ = { Length::from_value(0), sin(nextAngle) * radius, -cos(nextAngle) * radius };

		{
			const vec<Length, 3> midPos = (previousPosXZ + nextPosXZ) / 2;
			const auto displacement = nextPosXZ - previousPosXZ;
			const auto len = mag(displacement);
			mSegmentsXZ[i]->SetSize(len, thickness, depth);
			mSegmentsXZ[i]->SetPose(midPos + centeringOffset, GetQuatTowards(displacement));
		}

		{
			const vec<Length, 3> midPos = (previousPosYZ + nextPosYZ) / 2;
			const auto displacement = nextPosYZ - previousPosYZ;
			const auto len = mag(displacement);
			mSegmentsYZ[i]->SetSize(len, thickness, depth);
			mSegmentsYZ[i]->SetPose(midPos + centeringOffset, GetQuatTowards(displacement));
		}

		if (i < segmentCount - 1)
		{
			previousPosXZ = nextPosXZ;
			previousPosYZ = nextPosYZ;
			nextAngle += segmentAngle;
		}
	}

	{
		vec<Length, 3> nextPosXZ = { sin(nextAngle) * radius, Length::from_value(0), -cos(nextAngle) * radius };
		vec<Length, 3> nextPosYZ = { Length::from_value(0), sin(nextAngle) * radius, -cos(nextAngle) * radius };

		{
			const auto displacement = nextPosXZ - previousPosXZ;
			mSegmentEndRight->SetSize({ 2 * thickness, 2 * thickness, depth });
			mSegmentEndRight->SetPose(nextPosXZ + centeringOffset, GetQuatTowards(displacement) * quat<double>(rotz_quat(-quarter_tau)));
		}

		{
			const auto displacement = nextPosYZ - previousPosYZ;
			mSegmentEndTop->SetSize({ 2 * thickness, 2 * thickness, depth });
			mSegmentEndTop->SetPose(nextPosYZ + centeringOffset, GetQuatTowards(displacement) * quat<double>(rotz_quat(-quarter_tau)));
		}
	}

	SetPreferredSize(mArcLength, mArcLength, depth);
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

	const vec<double, 3> trackZ =
		normalized
		(
			cross
			(
				cross(trackNormal, normalized(oldPosition)),
				trackNormal
			)
		);

	const auto nDistance = dot(trackNormal, oldPosition) - track->mOffset;
	const auto zDistance = dot(trackZ, oldPosition) - cos(asin(track->mOffset/mRadius)) * mRadius;
	const auto positionAdjustment = nDistance*trackNormal + zDistance*trackZ;

	vec<Length, 3> newPosition = oldPosition - positionAdjustment;
	newPosition = normalized(newPosition) * mRadius;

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

bool OrbitHandle::GetGrabTargetableImpl() const
{
	return true;
}

void OrbitHandle::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	mSegmentEndLeft->SetMaterial(newStyle.Model.Material);
	mSegmentEndRight->SetMaterial(newStyle.Model.Material);
	mSegmentEndBottom->SetMaterial(newStyle.Model.Material);
	mSegmentEndTop->SetMaterial(newStyle.Model.Material);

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
	{
		position = newPose->Position;

		const auto oldRadius = mag(position);
		const auto newRadius = clamp(oldRadius, mRadiusMin, mRadiusMax);
		position = (newRadius/oldRadius)*position;
	}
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
