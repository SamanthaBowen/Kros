#include <cmath>
#include <boost/qvm/quat_operations.hpp>

#include "Unicorn/Xr/Gestures/Grab.hpp"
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
	mCube(AddChildUnowned(make_unique<Cube>())),
	mIsHighlighted(false)
{
	AddSizeChangedHandler([this](auto &&, auto &&newSize){ mCube->SetSize(newSize); });
	SetSize(0.1*m, 0.1*m, 0.1*m);
}

void TestWidget::HandleThemeChanged()
{
	if (mIsHighlighted)
		mCube->SetMaterial(GetTheme()->GetMaterial(Material::Highlighted));
	else
		mCube->SetMaterial(GetTheme()->GetMaterial(Material::Regular));
}

bool TestWidget::GetPointingTargetableImpl() const
{
	return true;
}

bool TestWidget::GetGrabTargetableImpl() const
{
	return false;
}

void TestWidget::HandlePointingStarted()
{
	mIsHighlighted = true;
	mCube->SetMaterial(GetTheme()->GetMaterial(Material::Highlighted));
}

void TestWidget::HandlePointingEnded()
{
	mIsHighlighted = false;
	mCube->SetMaterial(GetTheme()->GetMaterial(Material::Regular));
}

void TestWidget::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	// mHighlighted = true;
	//mCube->SetMaterial(Material::Highlighted);
}

void TestWidget::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	// mHighlighed = false;
	//mCube->SetMaterial(Material::Regular);
}
