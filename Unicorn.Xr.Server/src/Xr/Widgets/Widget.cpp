#include <utility>
#include "Widget.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;

Widget::Widget(const std::string &name) :
	Entity(name),
	mSize({{1, 1, 1}})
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

void Widget::OnGestureMade(shared_ptr<Gesture> gesture)
{
	mGestureMade(gesture);
}

void Widget::OnGestureUnmade(shared_ptr<Gesture> gesture)
{
	mGestureUnmade(gesture);
}
