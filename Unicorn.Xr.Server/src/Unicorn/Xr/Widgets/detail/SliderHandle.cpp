#define BOOST_BIND_NO_PLACEHOLDERS

#include "SliderHandle.hpp"

#include <boost/algorithm/clamp.hpp>

#include "Unicorn/Xr/Gestures/RelativeGrab.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::algorithm;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::detail;

SliderHandle::SliderHandle(shared_ptr<Source<pair<double, double>>> boundsSource) :
	mCube(AddChildUnowned(make_unique<Cube>())),
	mIsHighlighted(false),
	mIsEnabled(true),
	mAxis(Axis::X),
	mMinPa(),
	mMaxPa(),
	mGrabMoveExcess(0.0*m),
	mBoundsSource(move(boundsSource))
{
}

bool SliderHandle::GetGrabTargetable() const
{
	return mIsEnabled;
}

bool SliderHandle::GetIsGrabbed() const
{
	return bool(mGrab);
}

bool SliderHandle::GetIsEnabled() const
{
	return mIsEnabled;
}

void SliderHandle::SetIsEnabled(bool isEnabled)
{
	mIsEnabled = isEnabled;
}

Axis SliderHandle::GetAxis() const
{
	return mAxis;
}

void SliderHandle::SetAxis(Axis axis)
{
	mAxis = axis;
	UpdateParts();
}

double SliderHandle::GetMinimumNocrash() const
{
	return mBoundsSource.TryGetValue().value_or(pair<double, double> {0, 0}).first;
}

double SliderHandle::GetMaximumNocrash() const
{
	return mBoundsSource.TryGetValue().value_or(pair<double, double> {0, 0}).second;
}

void SliderHandle::SetMinPa(Length minPa)
{
	mMinPa = minPa;
}

void SliderHandle::SetMaxPa(Length maxPa)
{
	mMaxPa = maxPa;
}

void SliderHandle::SetMaterials(const Styling::Material &materialBase, const Styling::Material &materialHighlighted)
{
	mMaterialBase = materialBase;
	mMaterialHighlighted = materialHighlighted;
	
	if (mIsHighlighted)
		mCube->SetMaterial(*mMaterialBase);
	else
		mCube->SetMaterial(*mMaterialHighlighted);
}

void SliderHandle::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	mCube->SetSize(newSize);
}

void SliderHandle::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	AttachGrab(grab);
}

void SliderHandle::AttachGrab(const shared_ptr<Grab> &grab)
{
	if (!mGrab)
	{
		mGrab = make_shared<RelativeGrab>(grab, GetParent());

		mGrabUnmadeConnection =
			mGrab->GetAbsolute()->AddUnmadeHandler(bind(&SliderHandle::DetachGrab, this));

		mGrabMoveConnection =
			mGrab->AddPoseChangedHandler(bind(&SliderHandle::OnGrabMoved, this, _1, _2));

		mIsHighlighted = true;
		
		if (mMaterialHighlighted)
			mCube->SetMaterial(*mMaterialHighlighted);
	}
}

void SliderHandle::DetachGrab()
{
	mGrabUnmadeConnection.disconnect();
	mGrabMoveConnection.disconnect();
	mGrab = nullptr;
	mIsHighlighted = false;
	
	if (mMaterialBase)
		mCube->SetMaterial(*mMaterialBase);
	
	mGrabMoveExcess = 0;

	mGrabDetached();
}

void SliderHandle::OnGrabMoved(const Pose &oldPose, const Pose &newPose)
{
	// TODO: For all Slider stuff involved, rename Pa to AlongPosition or something.
	
	const auto alongAxis = GetAxis();
	
	auto newGrabPosition = newPose.Position;
	auto deltaPa = alongAxis(newGrabPosition - oldPose.Position);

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
