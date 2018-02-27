#include "Widget.hpp"

#include <limits>
#include <stdexcept>
#include <utility>

#include <boost/algorithm/clamp.hpp>

#include "Unicorn/Xr/Gestures/Pointing.hpp"
#include "Unicorn/Xr/Gestures/Touch.hpp"

using namespace std;

using boost::algorithm::clamp;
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
	mSize({0, 0, 0}),
	mSizeMinimum({0.0, 0.0, 0.0}),
	mSizePreferred({{0.04, 0.04, 0.04}}),
	mSizeMaximum({numeric_limits<double>::infinity(), numeric_limits<double>::infinity(), numeric_limits<double>::infinity()}),
	mIsAutoSized(true),
	mAutoSizing({true, true, true}),
	mPointingCount(0),
	mTouchCount(0)
{
	SetGestureBoundingBox(Box(Pose(), mSize));
}

void Widget::SetSize(const vec<double, 3> &size)
{
	if (mIsAutoSized)
	{
		if
		(
			X(mAutoSizing) ||
			Y(mAutoSizing) ||
			Z(mAutoSizing)
		)
			SetIsAutoSized(false);
	}

	if (mIsAutoSized)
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

void Widget::SetSize(optional<double> width, optional<double> height, optional<double> depth)
{
	if (mIsAutoSized)
	{
		if
		(
			(width && X(mAutoSizing)) ||
			(height && Y(mAutoSizing)) ||
			(depth && Z(mAutoSizing))
		)
			SetIsAutoSized(false);
	}

	SetSizeInternal
	(
		{
			width ? *width : X(mSize),
			height ? *height : Y(mSize),
			depth ? *depth : Z(mSize)
		}
	);
}

void Widget::SetSizeInternal(const vec<double, 3> &size)
{
	vec<double, 3> oldSize = exchange(mSize, size);

	X(mSize) = clamp(X(mSize), X(mSizeMinimum), X(mSizeMaximum));
	Y(mSize) = clamp(Y(mSize), Y(mSizeMinimum), Y(mSizeMaximum));
	Z(mSize) = clamp(Z(mSize), Z(mSizeMinimum), Z(mSizeMaximum));

	SetGestureBoundingBox(Box(Pose(), mSize));

	if (mDebugSizeBox)
		mDebugSizeBox->SetScale(mSize);

	HandleSizeChanged(oldSize, mSize);
	mSizeChanged(oldSize, mSize);
}

void Widget::SetMinimumSize(const vec<double, 3> &minimumSize)
{
	vec<double, 3> oldSizeMinimum = exchange(mSizeMinimum, minimumSize);

	// Update size.
	SetSizeInternal(GetSize());

	mSizeMinimumChanged(oldSizeMinimum, mSizeMinimum);
}

void Widget::SetMaximumSize(const vec<double, 3> &maximumSize)
{
	vec<double, 3> oldSizeMaximum = exchange(mSizeMaximum, maximumSize);

	// Update size.
	SetSizeInternal(GetSize());

	mSizeMaximumChanged(oldSizeMaximum, mSizeMaximum);
}

void Widget::SetPreferredSize(const vec<double, 3> &preferredSize)
{
	vec<double, 3> oldSizePreferred = exchange(mSizePreferred, preferredSize);

	if (mIsAutoSized)
		SetSizeInternal(GetAutomaticSize());

	HandlePreferredSizeChanged(oldSizePreferred, mSizePreferred);
	mSizePreferredChanged(oldSizePreferred, mSizePreferred);
}

void Widget::SetIsAutoSized(bool isAutoSized)
{
	mIsAutoSized = isAutoSized;

	if (mIsAutoSized)
		SetSizeInternal(GetAutomaticSize());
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

	if (mIsAutoSized)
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

void Widget::SetDebugSizeBoxVisible(bool debugSizeBoxVisible)
{
	if (debugSizeBoxVisible)
	{
		if (!mDebugSizeBox)
		{
			mDebugSizeBox = yield_shared(new detail::Basics::Proxy());
			mDebugSizeBox->SetMesh(GetTheme()->GetWireCubeMesh());
			mDebugSizeBox->SetMaterial(GetTheme()->GetGreenMaterial());
			mDebugSizeBox->SetScale(mSize);

			AddChild(mDebugSizeBox);

			mDebugSizeBoxThemeChangedConnection =
				AddThemeChangedHandler
				(
					[this]()
					{
						mDebugSizeBox->SetMesh(GetTheme()->GetWireCubeMesh());
						mDebugSizeBox->SetMaterial(GetTheme()->GetGreenMaterial());
					}
				);
		}
	}
	else
	{
		if (mDebugSizeBox)
		{
			mDebugSizeBoxThemeChangedConnection.disconnect();
			RemoveChild(mDebugSizeBox);
			mDebugSizeBox = nullptr;
		}
	}
}
