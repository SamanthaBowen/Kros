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
	mPointingCount(0),
	mTouchCount(0)
{
	SetGestureBoundingBox(Box(Pose(), mSize));
}

const vec<double, 3> &Widget::GetSize() const
{
	return mSize;
}

void Widget::SetSize(const vec<double, 3> &size)
{
	if (X(size) < 0 || Y(size) < 0 || Z(size) < 0)
		throw invalid_argument("Widget size must have nonnegative dimensions.");

	vec<double, 3> oldSize = exchange(mSize, size);

	SetGestureBoundingBox(Box(Pose(), size));
	HandleSizeChanged(oldSize, size);
	mSizeChanged(oldSize, size);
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
		else if (dynamic_pointer_cast<const Touch>(gesture))
		{
			if (++mTouchCount == 1)
				HandleTouchStarted();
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
		else if (dynamic_pointer_cast<const Touch>(gesture))
		{
			if (--mTouchCount == 0)
				HandleTouchEnded();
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

void Widget::HandleTouchStarted()
{
}

void Widget::HandleTouchEnded()
{
}

void Widget::HandleGrabStarted(shared_ptr<Grab> grab)
{
}

void Widget::HandleGrabEnded(shared_ptr<Grab> grab)
{
}

void Widget::HandlePushStarted(shared_ptr<Push> push)
{
}

void Widget::HandlePushEnded(shared_ptr<Push> push)
{
}
