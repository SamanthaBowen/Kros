#include <utility>

#include "../Gestures/Pointing.hpp"
#include "../Gestures/Touch.hpp"
#include "Widget.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;

Widget::Widget(const std::string &name) :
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
	vec<double, 3> oldSize = exchange(mSize, size);

	SetGestureBoundingBox(Box(Pose(), size));
	mSizeChanged(oldSize, size);
}

bool Widget::GetGestureTargetable() const
{
	return true;
}

void Widget::OnTargetedByGesture(shared_ptr<Gesture> gesture)
{
	if (GetGestureTargetable() && !mGestures.count(gesture))
	{
		mGestures.insert(gesture);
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
	}
}

void Widget::OnUntargetedByGesture(shared_ptr<Gesture> gesture)
{
	if (mGestures.count(gesture))
	{
		mGestures.erase(gesture);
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
	}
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
