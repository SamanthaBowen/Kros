#define BOOST_BIND_NO_PLACEHOLDERS

#include "FreeformTest.hpp"

#include <cmath>
#include <string>

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/Flow/ContentDirection.hpp"

#include "Unicorn/Xr/Reference/HumanScale.hpp"
#include "Unicorn/Xr/Reference/HumanDummy.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"

#include "Unicorn/Xr/Widgets/Containers/FreeformSpaceContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/FreeformPanel.hpp"

#include "Unicorn/Xr/Widgets/Features/Label.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"
#include "Unicorn/Xr/Widgets/Features/TextLineField.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Tests;
using namespace Unicorn::Xr::Tests::Containers;

FreeformTest::FreeformTest() :
	Entity("Freeform Container Test")
{
	constexpr auto infLength =
		Length::from_value(numeric_limits<double>::infinity());

	auto superspace = make_shared<FreeformSpaceContainer>();
	superspace->SetSize(infLength, infLength, infLength);
	superspace->SetAllowUserArrangement(true);

	AddChild(superspace);

	auto space0 = superspace->AddWidget(make_shared<FreeformSpaceContainer>());
	space0->SetAllowUserArrangement(true);
	space0->SetPose({ 0.0*m, 0.0*m, -0.5*m }, identity_quat<double>());
	auto space0a = space0->AddWidget(make_shared<Label>("space0a", "Space 0"));
	auto space0m = space0->AddWidget(make_shared<Label>("", "Manual"));
	space0m->SetIsAutoSized(false);

	auto space1 = superspace->AddWidget(make_shared<FreeformSpaceContainer>());
	space1->SetPose({ 0.5*m, 0.0*m, 0.0*m }, roty_quat(-acos(0.0)));
	auto space1a = space1->AddWidget(make_shared<Label>("", "Space 1"));
	auto space1m = space1->AddWidget(make_shared<Label>("", "Manual"));
	space1m->SetIsAutoSized(false);
	superspace->SetWidgetSizeMode(space1.get(), FreeformSpaceContainer::SizeMode::Manual);
	space1->SetSize(0.125*m, 0.125*m, 0.125*m);

	/*
	auto panel0 = yield_shared(new FreeformPanel());
	superspace->AddWidget(panel0);
	panel0->SetPose({-0.5, 0.0, 0.0}, roty_quat(acos(0.0)));
	auto panel0a = yield_shared(new Label("", "Panel 0"));
	auto panel0m = yield_shared(new Label("", "Manual"));
	panel0m->SetIsAutoSized(false);
	panel0->AddWidget(panel0a);
	panel0->AddWidget(panel0m);

	auto panel1 = yield_shared(new FreeformPanel());
	superspace->AddWidget(panel1);
	panel1->SetPose({0.0, 0.0, 0.5}, roty_quat(2*acos(0.0)));
	auto panel1a = yield_shared(new Label("", "Panel 1"));
	auto panel1m = yield_shared(new Label("", "Manual"));
	panel1m->SetIsAutoSized(false);
	panel1->AddWidget(panel1a);
	panel1->AddWidget(panel1m);
	*/
}
