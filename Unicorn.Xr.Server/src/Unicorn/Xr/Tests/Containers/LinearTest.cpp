#define BOOST_BIND_NO_PLACEHOLDERS

#include "LinearTest.hpp"

#include <cmath>
#include <string>

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Xr/Flow/ContentDirection.hpp"

#include "Unicorn/Xr/Reference/HumanScale.hpp"
#include "Unicorn/Xr/Reference/HumanDummy.hpp"

#include "Unicorn/Xr/Widgets/Containers/FreeformSpace.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearSpace.hpp"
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
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Tests;
using namespace Unicorn::Xr::Tests::Containers;

LinearTest::LinearTest() :
	Entity("Linear Container Test")
{
	auto superspace = yield_shared(new FreeformSpace());
	superspace->SetSize({numeric_limits<double>::infinity(), numeric_limits<double>::infinity(), numeric_limits<double>::infinity()});
	superspace->SetAllowUserArrangement(true);

	AddChild(superspace);

	auto space0 = yield_shared(new LinearSpace());
	superspace->AddWidget(space0);
	space0->SetPose({0.0, 0.0, -0.5});
	space0->AddWidget(yield_shared(new Label("", "Space 0")));

	auto space1 = yield_shared(new LinearSpace());
	superspace->AddWidget(space1);
	space1->SetPose({0.5, 0.0, 0.0}, roty_quat(-acos(0.0)));
	space1->AddWidget(yield_shared(new Label("", "Space 1")));

	auto panel0 = yield_shared(new LinearPanel());
	superspace->AddWidget(panel0);
	panel0->SetPose({-0.5, 0.0, 0.0}, roty_quat(acos(0.0)));
	panel0->AddWidget(yield_shared(new Label("", "Panel 0")));

	auto panel1 = yield_shared(new LinearPanel());
	superspace->AddWidget(panel1);
	panel1->SetPose({0.0, 0.0, 0.5}, roty_quat(2*acos(0.0)));
	panel1->AddWidget(yield_shared(new Label("", "Panel 1")));
}
