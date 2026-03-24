/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <cmath>
#include <boost/qvm/quat_operations.hpp>

#include "Kros/XrUi/Gestures/Grab.hpp"
#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

#include "Kros/XrUi/detail/Theme.hpp"
#include "TestWidget.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils;

using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;

TestWidget::TestWidget() :
	Widget("Test Widget"),
	mCube(AddChildUnowned(make_unique<Cube>())),
	mIsHighlighted(false)
{
	AddSizeChangedHandler([this](auto &&, auto &&newSize){ mCube->SetSize(newSize); });

	SetPreferredSize(0.1*m, 0.1*m, 0.1*m);
}

void TestWidget::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	UpdateMaterial();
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
	UpdateMaterial();
}

void TestWidget::HandlePointingEnded()
{
	// TODO: Fix pointing gesture ending not working?
	mIsHighlighted = false;
	UpdateMaterial();
}

void TestWidget::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	// mHighlighted = true;
	//UpdateMaterial();
}

void TestWidget::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	// mHighlighed = false;
	//UpdateMaterial();
}

void TestWidget::UpdateMaterial()
{
	// TODO: Use pseudo tags to highlight instead of accent.

	if (mIsHighlighted)
		mCube->SetMaterial(GetEffectiveStyle().Model.Material);
	else
		mCube->SetMaterial(GetEffectiveStyle().Model.AccentMaterial);
}
