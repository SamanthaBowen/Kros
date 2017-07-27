#include <stdexcept>
#include <utility>

#include "../Gestures/Pointing.hpp"
#include "../Gestures/Touch.hpp"
#include "Widget.hpp"

using namespace std;

using boost::optional;
using namespace boost::qvm;
using namespace boost::signals2;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;

Widget::Widget() :
	Widget("Unnamed Widget")
{
}

Widget::Widget(const utf8 &name) :
	Entity(name),
	mSize({{1, 1, 1}}),
	mSizePreferred({{0.04, 0.04, 0.04}}),
	mAutoSizing({false, false, false}),
	mIsAutoSizedAny(false),
	mPointingCount(0),
	mTouchCount(0)
{
	SetGestureBoundingBox(Box(Pose(), mSize));
}

void Widget::SetSize(const vec<double, 3> &size)
{
	if (mIsAutoSizedAny)
	{
		vec<double, 3> autoSize;

		X(autoSize) = X(mAutoSizing) ? X(mSizePreferred) : X(size);
		Y(autoSize) = Y(mAutoSizing) ? Y(mSizePreferred) : Y(size);
		Z(autoSize) = Z(mAutoSizing) ? Z(mSizePreferred) : Z(size);

		SetSizeInternal(autoSize);
	}
	else
		SetSizeInternal(size);
}

void Widget::SetSizeInternal(const vec<double, 3> &size)
{
	vec<double, 3> oldSize = exchange(mSize, size);

	X(mSize) = max(X(mSize), 0.0);
	Y(mSize) = max(Y(mSize), 0.0);
	Z(mSize) = max(Z(mSize), 0.0);

	SetGestureBoundingBox(Box(Pose(), size));
	HandleSizeChanged(oldSize, size);
	mSizeChanged(oldSize, size);
}

void Widget::SetPreferredSize(const vec<double, 3> &preferredSize)
{
	vec<double, 3> oldSizePreferred = exchange(mSizePreferred, preferredSize);

	if (mIsAutoSizedAny)
		SetSizeInternal(GetAutomaticSize());

	mSizePreferredChanged(oldSizePreferred, mSizePreferred);
}

vec<double, 3> Widget::GetAutomaticSize() const
{
	vec<double, 3> autoSize;

	X(autoSize) = X(mAutoSizing) ? X(mSizePreferred) : X(mSize);
	Y(autoSize) = Y(mAutoSizing) ? Y(mSizePreferred) : Y(mSize);
	Z(autoSize) = Z(mAutoSizing) ? Z(mSizePreferred) : Z(mSize);

	return autoSize;
}

void Widget::SetAutoSizing(const vec<bool, 3> &autoSizing)
{
	mAutoSizing = autoSizing;

	mIsAutoSizedAny = X(mAutoSizing) || Y(mAutoSizing) || Z(mAutoSizing);

	if (mIsAutoSizedAny)
		SetSizeInternal(GetAutomaticSize());
}

optional<ContentFlow> Widget::GetSpecifiedFlow() const
{
	return mFlowSpecified;
}

void Widget::SetFlow(optional<ContentFlow> flow)
{
	auto oldFlow = exchange(mFlowSpecified, flow);

	OnSpecifiedFlowChange(oldFlow, flow);
}

Widget::GestureSubscription::GestureSubscription(connection &&unmadeConnection) :
	UnmadeConnection(unmadeConnection)
{
}

bool Widget::GetIsBeingTouched() const
{
	return mTouchCount > 0;
}

void Widget::OnTargetedByGesture(shared_ptr<Gesture> gesture)
{
	if (!mGestureSubscriptions.count(gesture))
	{
		mGestureSubscriptions.emplace
		(
			piecewise_construct,
			make_tuple(gesture),
			make_tuple(gesture->AddUnmadeHandler([this, gesture] (){ OnUntargetedByGesture(gesture); }))
		);
		mTargetedByGesture(gesture);

		if (dynamic_pointer_cast<const Pointing>(gesture))
		{
			if (++mPointingCount == 1)
				HandlePointingStarted();
		}
		else if (const auto &touch = dynamic_pointer_cast<Touch>(gesture))
		{
			++mTouchCount;
			HandleTouchStarted(touch);
		}
		else if (const auto &grab = dynamic_pointer_cast<Grab>(gesture))
			HandleGrabStarted(grab);
		else if (const auto &push = dynamic_pointer_cast<Push>(gesture))
			HandlePushStarted(push);
	}
}

void Widget::OnUntargetedByGesture(shared_ptr<Gesture> gesture)
{
	if (mGestureSubscriptions.count(gesture))
	{
		mGestureSubscriptions.erase(gesture);
		mUntargetedByGesture(gesture);

		if (dynamic_pointer_cast<const Pointing>(gesture))
		{
			if (--mPointingCount == 0)
				HandlePointingEnded();
		}
		else if (const auto &touch = dynamic_pointer_cast<Touch>(gesture))
		{
			--mTouchCount;

			HandleTouchEnded(touch);
		}
		else if (const auto &grab = dynamic_pointer_cast<Grab>(gesture))
			HandleGrabEnded(grab);
		else if (const auto &push = dynamic_pointer_cast<Push>(gesture))
			HandlePushEnded(push);
	}
}

void Widget::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
}

void Widget::HandlePointingStarted()
{
}

void Widget::HandlePointingEnded()
{
}

void Widget::HandleTouchStarted(const shared_ptr<Touch> &touch)
{
}

void Widget::HandleTouchEnded(const shared_ptr<Touch> &touch)
{
}

void Widget::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
}

void Widget::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
}

void Widget::HandlePushStarted(const shared_ptr<Push> &push)
{
}

void Widget::HandlePushEnded(const shared_ptr<Push> &push)
{
}
