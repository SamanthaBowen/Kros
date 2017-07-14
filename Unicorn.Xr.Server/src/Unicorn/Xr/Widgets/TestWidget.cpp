#include <cmath>
#include <boost/qvm/quat_operations.hpp>

#include "../Gestures/Grab.hpp"

#include "TestWidget.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;

using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets;

TestWidget::TestWidget() :
	Widget("Test Widget"),
	mCube(yield_shared(new Cube()))
{
	AddChild(mCube);

	AddSizeChangedHandler([this](auto &&, auto &&newSize){ mCube->SetSize(newSize); });
	SetSize({{0.1, 0.1, 0.1}});
}

bool TestWidget::GetPointingTargetable() const
{
	return true;
}

bool TestWidget::GetGrabTargetable() const
{
	return false;
}

void TestWidget::HandlePointingStarted()
{
	//mCube->SetHighlighted(true);
}

void TestWidget::HandlePointingEnded()
{
	//mCube->SetHighlighted(false);
}

void TestWidget::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	//mCube->SetHighlighted(true);
}

void TestWidget::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	//mCube->SetHighlighted(false);
}
