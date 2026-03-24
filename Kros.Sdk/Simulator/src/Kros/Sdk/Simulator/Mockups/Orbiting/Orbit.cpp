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

#include "Orbit.hpp"

#include <boost/qvm/quat_operations.hpp>

#include <Kros/Utils/Math/Constants.hpp>
#include <Kros/Utils/Math/euler_angle.hpp>
#include <Kros/XrUi/Reference/HumanScale.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>

#include "OrbitHandle.hpp"
#include "OrbitMount.hpp"
#include "OrbitTrack.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils::Math;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::Sdk::Simulator::Mockups::Orbiting;

namespace
{
	template <typename E>
	E *AnchorEntity(unique_ptr<E> entity, const unique_ptr<SpatialAnchor> &anchor)
	{
		E *entityPtr = entity.get();

		anchor->SetInnerEntity(move(entity));
		return entityPtr;
	}
}

Orbit::Orbit(Space worldSpace, Space viewerSpace) :
	Orbit(move(worldSpace), move(viewerSpace), Human::ThumbTipReach::cRoughAvg/2)
{
}

Orbit::Orbit(Space worldSpace, Space viewerSpace, Length radius) :
	Entity("Orbit"),
	mRadius(radius),
	mHandleGrabCount(0),
	mTrackWorldXzAnchor(AddChildUnowned(make_unique<SpatialAnchor>(GetSpace(), worldSpace))),
	mTrackWorldXz(AnchorEntity(make_unique<OrbitTrack>(AxisPlane::XZ, mRadius, -20*cm, 16), mTrackWorldXzAnchor)),
	//mTrackWorldXz(AnchorEntity(make_unique<OrbitTrack>(AxisPlane::XZ, mRadius, 8), mTrackWorldXzAnchor)),
	mTrackViewerXzAnchor(AddChildUnowned(make_unique<SpatialAnchor>(GetSpace(), viewerSpace))),
	mTrackViewerXz(AnchorEntity(make_unique<OrbitTrack>(AxisPlane::XZ, mRadius, -20*cm, 16), mTrackViewerXzAnchor)),
	//mTrackViewerXz(AnchorEntity(make_unique<OrbitTrack>(AxisPlane::XZ, mRadius, 8), mTrackViewerXzAnchor)),
	mTrackViewerYzAnchor(AddChildUnowned(make_unique<SpatialAnchor>(GetSpace(), viewerSpace))),
	mTrackViewerYz(AnchorEntity(make_unique<OrbitTrack>(AxisPlane::YZ, mRadius, 8), mTrackViewerYzAnchor)),
	mHandleAnchor(AddChildUnowned(make_unique<SpatialAnchor>(GetSpace(), worldSpace))),
	mHandle
	(
		AnchorEntity
		(
			make_unique<OrbitHandle>
			(
				this,
				mRadius/2, 2*mRadius,	// Min and Max Radius
				mRadius,				// Initial Radius
				6*cm,					// Handle Axis Arc Length
				2						// Handle Axis Segment Count
			),
			mHandleAnchor
		)
	),
	mMount(AddChildUnowned(make_unique<OrbitMount>(mHandle, vec<Length, 2> { 0, 20*cm }))),
	mAdjustedRootSpace(make_shared<SpaceOrigin>())
{
	mHandle->SetPose(Length::from_value(0), Length::from_value(0), -mRadius);
	mHandle->SnapToTrack(mTrackWorldXz);
	mHandle->SnapToTrack(mTrackViewerYz);
	
	mTrackWorldXz->SetSpecifiedIsPresented(false);
	mTrackViewerXz->SetSpecifiedIsPresented(false);
	mTrackViewerYz->SetSpecifiedIsPresented(false);

	mMount->UpdatePose();

	mRootChangedConnection = AddRootChangedHandler(bind(&Orbit::UpdateAdjustedRootSpace, this));
	mHandlePoseChangedConnection = mHandle->AddPoseChangedHandler(bind(&Orbit::UpdateAdjustedRootSpace, this));
	UpdateAdjustedRootSpace();
}

Orbit::~Orbit()
{
}

Space Orbit::GetAdjustedRootSpace() const
{
	return mAdjustedRootSpace;
}

Length Orbit::GetRadius() const
{
	return mRadius;
}

void Orbit::SetWorldSpace(Space worldSpace)
{
	mTrackWorldXzAnchor->SetOrientationSpace(worldSpace);
	mHandleAnchor->SetOrientationSpace(worldSpace);
}

void Orbit::SetViewerSpace(Space viewerSpace)
{
	mTrackViewerXzAnchor->SetOrientationSpace(viewerSpace);
	mTrackViewerYzAnchor->SetOrientationSpace(viewerSpace);
}

void Orbit::SetMountedEntity(Entity *entity)
{
	mMount->SetInnerEntity(entity);
}

void Orbit::SetMountedEntity(shared_ptr<Entity> entity)
{
	mMount->SetInnerEntity(move(entity));
}

void Orbit::SetRadius(Length radius)
{
	mRadius = radius;
	mHandle->SetRadius(radius);
	mTrackWorldXz->SetRadius(radius);
	mTrackViewerXz->SetRadius(radius);
	mTrackViewerYz->SetRadius(radius);
	mMount->UpdatePose();
}

void Orbit::SetIsHandleEnabled(bool isHandleEnabled)
{
	mHandle->SetSpecifiedIsPresented(isHandleEnabled);
}

void Orbit::AddHandleGrab()
{
	if (++mHandleGrabCount > 0)
	{
		mTrackWorldXz->SetSpecifiedIsPresented(true);
		mTrackViewerXz->SetSpecifiedIsPresented(true);
		mTrackViewerYz->SetSpecifiedIsPresented(true);
	}
}

void Orbit::RemoveHandleGrab()
{
	if (--mHandleGrabCount <= 0)
	{
		mTrackWorldXz->SetSpecifiedIsPresented(false);
		mTrackViewerXz->SetSpecifiedIsPresented(false);
		mTrackViewerYz->SetSpecifiedIsPresented(false);
	}
}

void Orbit::UpdateAdjustedRootSpace()
{
	const auto handleOrientation = euler_angle(mHandle->GetAbsoluteOrientation());

	if (const auto root = GetRoot())
	{
		mAdjustedRootSpace->Update
		(
			root->GetSpace(),
			SpaceRelation::GetStaticRelation
			(
				Pose(quat<double>(roty_quat(handleOrientation.Yaw.value())))
			)
		);
	}
}
