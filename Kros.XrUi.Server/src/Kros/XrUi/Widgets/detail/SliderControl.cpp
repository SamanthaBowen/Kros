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

#include "SliderControl.hpp"

#include <boost/algorithm/clamp.hpp>

#include "Kros/XrUi/Gestures/RelativeGrab.hpp"
#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::algorithm;
using namespace boost::qvm;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::detail;

SliderControl::SliderControl(shared_ptr<Source<pair<double, double>>> boundsSource) :
	mCube(AddChildUnowned(make_unique<Cube>())),
	mIsEnabled(true),
	mAxis(Axis::X),
	mMinPa(),
	mMaxPa(),
	mGrabMoveExcess(0.0*m),
	mBoundsSource(move(boundsSource))
{
}

bool SliderControl::GetGrabTargetableImpl() const
{
	return mIsEnabled;
}

bool SliderControl::GetIsGrabbed() const
{
	return bool(mGrab);
}

bool SliderControl::GetIsEnabled() const
{
	return mIsEnabled;
}

void SliderControl::SetIsEnabled(bool isEnabled)
{
	mIsEnabled = isEnabled;
}

Axis SliderControl::GetAxis() const
{
	return mAxis;
}

void SliderControl::SetAxis(Axis axis)
{
	mAxis = axis;
	UpdateParts();
}

double SliderControl::GetMinimumNocrash() const
{
	return mBoundsSource.TryGetValue().value_or(pair<double, double> {0, 0}).first;
}

double SliderControl::GetMaximumNocrash() const
{
	return mBoundsSource.TryGetValue().value_or(pair<double, double> {0, 0}).second;
}

void SliderControl::SetMinPa(Length minPa)
{
	mMinPa = minPa;
}

void SliderControl::SetMaxPa(Length maxPa)
{
	mMaxPa = maxPa;
}

void SliderControl::SetMaterial(const Material &material)
{
	mCube->SetMaterial(material);
}

void SliderControl::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	mCube->SetSize(newSize);
}

void SliderControl::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	AttachGrab(grab);
}

void SliderControl::AttachGrab(const shared_ptr<Grab> &grab)
{
	if (!mGrab)
	{
		mGrab = make_shared<RelativeGrab>(grab, GetParent()->GetSpace());

		mGrabUnmadeConnection =
			mGrab->GetAbsolute()->AddUnmadeHandler(bind(&SliderControl::DetachGrab, this));

		mGrabMoveConnection =
			mGrab->AddPoseChangedHandler(bind(&SliderControl::OnGrabMoved, this, _1, _2));
	}
}

void SliderControl::DetachGrab()
{
	mGrabUnmadeConnection.disconnect();
	mGrabMoveConnection.disconnect();
	mGrab = nullptr;
	
	mGrabMoveExcess = 0;

	mGrabDetached();
}

void SliderControl::OnGrabMoved(const optional<Pose> &oldPose, const optional<Pose> &newPose)
{
	// TODO: For all Slider stuff involved, rename Pa to AlongPosition or something.
	
	const auto alongAxis = GetAxis();
	
	// HACK: If there is no spatial relation, use default pose.
	const auto oldGrabPosition = oldPose.value_or(Pose()).Position;
	auto newGrabPosition = newPose.value_or(Pose()).Position;
	
	auto deltaPa = alongAxis(newGrabPosition - oldGrabPosition);

	if (mGrabMoveExcess < 0*m)
	{
		if (-mGrabMoveExcess < deltaPa)
		{
			deltaPa += mGrabMoveExcess;
			mGrabMoveExcess = 0;
		}
		else
		{
			mGrabMoveExcess += deltaPa;
			deltaPa = 0;
		}
	}
	else if (0*m < mGrabMoveExcess)
	{
		if (deltaPa < -mGrabMoveExcess)
		{
			deltaPa += mGrabMoveExcess;
			mGrabMoveExcess = 0;
		}
		else
		{
			mGrabMoveExcess += deltaPa;
			deltaPa = 0;
		}
	}

	auto position = GetPosition();
	alongAxis(position) = alongAxis(position) + deltaPa;

	if (alongAxis(position) < mMinPa)
	{
		mGrabMoveExcess = alongAxis(position) - mMinPa;
		alongAxis(position) = mMinPa;
	}
	else if (mMaxPa < alongAxis(position))
	{
		mGrabMoveExcess = alongAxis(position) - mMaxPa;
		alongAxis(position) = mMaxPa;
	}
	
	SetPosition(position);
	
	// TODO: Decide if grabs should "slip".
	// Check if the grab has slipped off the handle.
	/*
	newGrabPosition -= position;
	alongAxis(newGrabPosition) = 0;
	if (!GetGestureBoundingBox().Contains(newGrabPosition))
		DetachGrab();
	*/
}
