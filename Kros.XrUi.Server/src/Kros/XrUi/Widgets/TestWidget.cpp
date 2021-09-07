#include <cmath>
#include <boost/qvm/quat_operations.hpp>

#include "Kros/XrUi/Gestures/Grab.hpp"
#include "Kros/XrUi/Reference/Metric.hpp"

#include "Kros/XrUi/detail/Theme.hpp"
#include "TestWidget.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils;

using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Widgets;

TestWidget::TestWidget() :
	Widget("Test Widget"),
	mCube(AddChildUnowned(make_unique<Cube>())),
	mIsHighlighted(false)
{
	AddSizeChangedHandler([this](auto &&, auto &&newSize){ mCube->SetSize(newSize); });

	SetPreferredSize(0.1*m, 0.1*m, 0.1*m);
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
