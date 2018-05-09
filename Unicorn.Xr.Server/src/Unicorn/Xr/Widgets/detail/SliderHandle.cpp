#define BOOST_BIND_NO_PLACEHOLDERS

#include "SliderHandle.hpp"

#include <boost/algorithm/clamp.hpp>

#include "Unicorn/Xr/Gestures/RelativeGrab.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::algorithm;
using namespace boost::qvm;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets::detail;

SliderHandle::SliderHandle() :
	mWrapperSource(make_shared<Sources::StorageSource<double>>()),
	mIsEnabled(true),
	mOrientation(ContentOrientation::Horizontal),
	mMinPa(),
	mMaxPa(),
	mCube(AddChild(make_shared<Cube>())),
	mGrabMoveExcess(0.0)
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

ContentOrientation SliderHandle::GetFlowOrientation() const
{
	return mOrientation;
}

void SliderHandle::SetFlowOrientation(ContentOrientation orientation)
{
	mOrientation = orientation;
}

double SliderHandle::GetValue()
{
	return mWrapperSource.GetValue();
}

double SliderHandle::GetValueNocrash()
{
	if (auto value = mWrapperSource.TryGetValue())
		return *value;
	else
		return 0;
}

void SliderHandle::SetValue(double value)
{
	mWrapperSource.SetValue(value);
}

void SliderHandle::SetMinPa(double minPa)
{
	mMinPa = minPa;
}

void SliderHandle::SetMaxPa(double maxPa)
{
	mMaxPa = maxPa;
}

void SliderHandle::HandleThemeChanged()
{
	UpdateParts();
}

void SliderHandle::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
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

		mCube->SetHighlighted(true);
	}
}

void SliderHandle::DetachGrab()
{
	mGrabUnmadeConnection.disconnect();
	mGrabMoveConnection.disconnect();
	mGrab = nullptr;
	mCube->SetHighlighted(false);
	mGrabMoveExcess = 0;

	mGrabDetached();
}

void SliderHandle::OnGrabMoved(const Pose &oldPose, const Pose &newPose)
{
	auto newGrabPosition = newPose.Position;
	auto deltaPa = Pa(newGrabPosition - oldPose.Position);

	if (mGrabMoveExcess < 0)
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
	else if (0 < mGrabMoveExcess)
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
	Pa(position) = Pa(position) + deltaPa;

	if (Pa(position) < mMinPa)
	{
		mGrabMoveExcess = Pa(position) - mMinPa;
		Pa(position) = mMinPa;
	}
	else if (mMaxPa < Pa(position))
	{
		mGrabMoveExcess = Pa(position) - mMaxPa;
		Pa(position) = mMaxPa;
	}

	SetPosition(position);

	// TODO: Decide if grabs should "slip".
	// Check if the grab has slipped off the handle.
	/*
	newGrabPosition -= position;
	Pa(newGrabPosition) = 0;
	if (!GetGestureBoundingBox().Contains(newGrabPosition))
		DetachGrab();
	*/
}

void SliderHandle::UpdateParts()
{
	auto &&theme = GetTheme();
	auto thickness = theme->GetSliderHandleThickness();
	auto height = theme->GetSliderHandleHeight();
	auto depth = theme->GetSliderHandleDepth();

	switch (mOrientation)
	{
		case ContentOrientation::Horizontal:
		default:
			SetSize({thickness, height, depth});
			break;
		case ContentOrientation::Vertical:
			SetSize({height, thickness, depth});
			break;
	}
}
