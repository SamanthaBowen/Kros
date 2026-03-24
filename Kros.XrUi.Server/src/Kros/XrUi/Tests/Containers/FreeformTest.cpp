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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "FreeformTest.hpp"

#include <cmath>
#include <string>

#include <Kros/Utils/Text/utf.hpp>

#include "Kros/XrUi/Reference/HumanScale.hpp"
#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

#include "Kros/XrUi/Widgets/Containers/FreeformContainer.hpp"

#include "Kros/XrUi/Widgets/Features/Label.hpp"
#include "Kros/XrUi/Widgets/Features/TextField.hpp"
#include "Kros/XrUi/Widgets/Features/TextLineField.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::XrUi::Tests;
using namespace Kros::XrUi::Tests::Containers;

FreeformTest::FreeformTest() :
	Entity("Freeform Container Test")
{
	constexpr auto infLength =
		Length::from_value(numeric_limits<double>::infinity());

	auto superspace = make_shared<FreeformContainer>();
	superspace->SetSpecifiedSize(infLength, infLength, infLength);
	superspace->SetAllowUserArrangement(true);

	AddChild(superspace);

	auto space0 = superspace->AddWidget(make_shared<FreeformContainer>());
	space0->SetAllowUserArrangement(true);
	space0->SetPose({ 0.0*m, 0.0*m, -0.5*m }, identity_quat<double>());
	auto space0a = space0->AddWidget(make_shared<Label>("space0a", "Space 0"));
	auto space0m = space0->AddWidget(make_shared<Label>("", "Manual"));
	space0m->SetSpecifiedStyle({ LayoutStyleSpec { Resizability(true) } });

	auto space1 = superspace->AddWidget(make_shared<FreeformContainer>());
	space1->SetPose({ 0.5*m, 0.0*m, 0.0*m }, roty_quat(-acos(0.0)));
	auto space1a = space1->AddWidget(make_shared<Label>("", "Space 1"));
	auto space1m = space1->AddWidget(make_shared<Label>("", "Manual"));
	space1m->SetSpecifiedStyle({ LayoutStyleSpec { Resizability(true) } });
	space1->SetSpecifiedStyle({ LayoutStyleSpec { PhysicalSizeSpec { 0.125*m, 0.125*m, 0.125*m }, Resizability(true) } });

	auto panel0 = make_shared<FreeformContainer>();
	panel0->SetArrangeableDimensions(true, true, false);
	superspace->AddWidget(panel0);
	panel0->SetPose({ -0.5*m, 0.0*m, 0.0*m }, roty_quat(acos(0.0)));
	auto panel0a = make_shared<Label>("", "Panel 0");
	auto panel0m = make_shared<Label>("", "Manual");
	panel0m->SetSpecifiedStyle({ LayoutStyleSpec { Resizability(true, true, false) } });
	panel0->AddWidget(panel0a);
	panel0->AddWidget(panel0m);

	auto panel1 = make_shared<FreeformContainer>();
	panel1->SetArrangeableDimensions(true, true, false);
	superspace->AddWidget(panel1);
	panel1->SetPose({ 0.0*m, 0.0*m, 0.5*m }, roty_quat(2*acos(0.0)));
	auto panel1a = make_shared<Label>("", "Panel 1");
	auto panel1m = make_shared<Label>("", "Manual");
	panel1m->SetSpecifiedStyle({ LayoutStyleSpec { Resizability(true, true, false) } });
	panel1->AddWidget(panel1a);
	panel1->AddWidget(panel1m);
}
