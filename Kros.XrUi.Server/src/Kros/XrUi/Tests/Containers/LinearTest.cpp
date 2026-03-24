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

#include "LinearTest.hpp"

#include <cmath>
#include <string>

#include <Kros/Utils/Text/utf.hpp>

#include "Kros/XrUi/Reference/HumanScale.hpp"
#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

#include "Kros/XrUi/Widgets/Containers/FreeformContainer.hpp"
#include "Kros/XrUi/Widgets/Containers/LinearContainer.hpp"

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

LinearTest::LinearTest() :
	Entity("Linear Container Test")
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	auto superspace = make_shared<FreeformContainer>();
	superspace->SetSpecifiedSize({ infLength, infLength, infLength });
	superspace->SetAllowUserArrangement(true);

	AddChild(superspace);

	auto space0 = superspace->AddWidget(make_shared<LinearContainer>());
	space0->SetAllowUserArrangement(true);
	space0->SetPose({ 0.0*m, 0.0*m, -0.5*m }, identity_quat<double>());

	space0->AddWidget(make_shared<Label>("", "Space 0"))->SetSpecifiedStyle
	(
		{ LayoutStyleSpec { LogicalSizeSpec { SizeLengthSpec::Unspecified, SizeLengthContainerRatio(1) }, LogicalResizabilitySpec { false, true } } }
	);

	space0->AddWidget(make_shared<Label>("", "1"));

	space0->AddWidget(make_shared<Label>("", "2"))->SetSpecifiedStyle
	(
		{ LayoutStyleSpec { LogicalSizeSpec { SizeLengthSpec::Unspecified, SizeLengthContainerRatio(1) }, LogicalResizabilitySpec { false, true } } }
	);

	space0->SetSpecifiedStyle({ LayoutStyleSpec { PhysicalSizeSpec { 0.25*m, 0.25*m, 0.25*m }, Resizability(true) } });

	auto space1 = superspace->AddWidget(make_shared<LinearContainer>(DirectionSpec::Next));
	space1->SetPose({ 0.5*m, 0.0*m, 0.0*m }, roty_quat(-acos(0.0)));
	space1->AddWidget(make_shared<Label>("", "0"));
	space1->AddWidget(make_shared<Label>("", "Space 1"));
	space1->AddWidget(make_shared<Label>("", "2"));

	auto panel0 = superspace->AddWidget(make_shared<LinearContainer>(DirectionSpec::Next));
	panel0->SetAllowUserArrangement(true);
	panel0->SetPose({ -0.5*m, 0.0*m, 0.0*m }, roty_quat(acos(0.0)));
	panel0->AddWidget(make_shared<Label>("", "Panel 0"));
	panel0->AddWidget(make_shared<Label>("", "1"));
	panel0->AddWidget(make_shared<Label>("", "2"));

	auto panel1 = superspace->AddWidget(make_shared<LinearContainer>());
	panel1->SetPose({ 0.0*m, 0.0*m, 0.5*m }, roty_quat(2*acos(0.0)));
	panel1->AddWidget(make_shared<Label>("", "0"));
	panel1->AddWidget(make_shared<Label>("", "Panel 1"));
	panel1->AddWidget(make_shared<Label>("", "2"));
}
