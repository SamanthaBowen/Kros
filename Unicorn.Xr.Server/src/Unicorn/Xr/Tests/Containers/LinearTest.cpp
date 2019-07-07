#define BOOST_BIND_NO_PLACEHOLDERS

#include "LinearTest.hpp"

#include <cmath>
#include <string>

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/Flow/ContentDirection.hpp"

#include "Unicorn/Xr/Reference/HumanScale.hpp"
#include "Unicorn/Xr/Reference/HumanDummy.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"

#include "Unicorn/Xr/Widgets/Containers/FreeformSpaceContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearSpaceContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearPanel.hpp"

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

LinearTest::LinearTest() :
	Entity("Linear Container Test")
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	auto superspace = make_shared<FreeformSpaceContainer>();
	superspace->SetSize({ infLength, infLength, infLength });
	superspace->SetAllowUserArrangement(true);

	AddChild(superspace);

	auto space0 = superspace->AddWidget(make_shared<LinearSpaceContainer>());
	space0->SetAllowUserArrangement(true);
	space0->SetPose({ 0.0*m, 0.0*m, -0.5*m }, identity_quat<double>());
	space0->AddWidget(make_shared<Label>("", "Space 0"), LinearSpaceContainer::AlongSizeMode::MaximizedManual);
	space0->AddWidget(make_shared<Label>("", "1"), LinearSpaceContainer::AlongSizeMode::Preferred);
	space0->AddWidget(make_shared<Label>("", "2"), LinearSpaceContainer::AlongSizeMode::MaximizedManual);
	space0->SetIsAutoSized(false);
	space0->SetSize(0.25*m, 0.25*m, 0.25*m);

	auto space1 = superspace->AddWidget(make_shared<LinearSpaceContainer>(ContentDirection::Next));
	space1->SetPose({ 0.5*m, 0.0*m, 0.0*m }, roty_quat(-acos(0.0)));
	space1->AddWidget(make_shared<Label>("", "0"));
	space1->AddWidget(make_shared<Label>("", "Space 1"));
	space1->AddWidget(make_shared<Label>("", "2"));

	auto panel0 = superspace->AddWidget(make_shared<LinearSpaceContainer>(ContentDirection::Next));
	panel0->SetAllowUserArrangement(true);
	panel0->SetPose({ -0.5*m, 0.0*m, 0.0*m }, roty_quat(acos(0.0)));
	panel0->AddWidget(make_shared<Label>("", "Panel 0"));
	panel0->AddWidget(make_shared<Label>("", "1"));
	panel0->AddWidget(make_shared<Label>("", "2"));

	auto panel1 = superspace->AddWidget(make_shared<LinearSpaceContainer>());
	panel1->SetPose({ 0.0*m, 0.0*m, 0.5*m }, roty_quat(2*acos(0.0)));
	panel1->AddWidget(make_shared<Label>("", "0"));
	panel1->AddWidget(make_shared<Label>("", "Panel 1"));
	panel1->AddWidget(make_shared<Label>("", "2"));
}
