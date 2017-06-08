#include <cmath>
#include <boost/qvm/quat_operations.hpp>

#include "../Gestures/Pointing.hpp"

#include "TestWidget.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;

using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets;

TestWidget::TestWidget() :
	Widget("Test Widget"),
	mCube(yield_shared(new Cube())),
	mPointings(0)
{
	AddChild(mCube);

	AddSizeChangedHandler([this](auto &&, auto &&newSize){ mCube->SetSize(newSize); });
	SetSize({{0.1, 0.1, 0.1}});

	AddGestureMadeHandler([this](auto &&g) { HandleGestureMade(g); });
	AddGestureUnmadeHandler([this](auto &&g) { HandleGestureUnmade(g); });
}

void TestWidget::HandleGestureMade(shared_ptr<Gesture> gesture)
{
	if (dynamic_pointer_cast<Pointing>(gesture))
		HandlePointingMade();
}

void TestWidget::HandleGestureUnmade(shared_ptr<Gesture> gesture)
{
	if (dynamic_pointer_cast<Pointing>(gesture))
		HandlePointingUnmade();
}

void TestWidget::HandlePointingMade()
{
	if (++mPointings == 1)
		mCube->SetHighlighted(true);
}

void TestWidget::HandlePointingUnmade()
{
	if (--mPointings == 0)
		mCube->SetHighlighted(false);
}
