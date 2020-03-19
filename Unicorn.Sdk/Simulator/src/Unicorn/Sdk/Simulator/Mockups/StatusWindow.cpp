#include "StatusWindow.hpp"

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Statuses;
using namespace Unicorn::Sdk::Simulator::Reference;

StatusWindow::StatusWindow() :
	MinimalWindow("Status Window", Grey),
	mStatusesContainer(make_unique<LinearContainer>(DirectionSpec::NextLine)),
	mClock(mStatusesContainer->AddWidgetUnowned(make_unique<ClockStatus>()))
{
	SetInnerWidget(mStatusesContainer.get());
}
