#include <cmath>
#include <boost/qvm/quat_operations.hpp>

#include "../Gestures/Grab.hpp"

#include "Unicorn/Xr/Reference/Metric.hpp"

#include "TestWidget.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;

TestWidget::TestWidget() :
	Widget("Test Widget"),
	mCube(yield_shared(new Cube(Material::Regular)))
{
	AddChild(mCube);

	AddSizeChangedHandler([this](auto &&, auto &&newSize){ mCube->SetSize(newSize); });
	SetSize(0.1*m, 0.1*m, 0.1*m);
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
	mCube->SetMaterial(Material::Highlighted);
}

void TestWidget::HandlePointingEnded()
{
	mCube->SetMaterial(Material::Regular);
}

void TestWidget::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	//mCube->SetMaterial(Material::Highlighted);
}

void TestWidget::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	//mCube->SetMaterial(Material::Regular);
}
