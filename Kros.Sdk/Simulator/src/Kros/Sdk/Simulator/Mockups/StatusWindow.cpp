#include "StatusWindow.hpp"

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

#include "Statuses/GeolocationStatus.hpp"
#include "Statuses/RlPointTrackingStatus.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Statuses;
using namespace Unicorn::Sdk::Simulator::Reference;
using namespace Unicorn::Sdk::Simulator::Viewers;

StatusWindow::StatusWindow(SimulatorViewer *viewer) :
	MinimalWindow("Status Window", Grey),
	mStatusesContainer(make_unique<LinearContainer>(DirectionSpec::NextLine)),
	mClock(mStatusesContainer->AddWidgetUnowned(make_unique<ClockStatus>())),
	mMediaControl(mStatusesContainer->AddWidgetUnowned(make_unique<MediaControlStatus>(viewer))),
	mFramerate(mStatusesContainer->AddWidgetUnowned(make_unique<FramerateStatus>(viewer)))
{
	SetInnerWidget(mStatusesContainer.get());

	if (auto geoMeasurer = viewer->GetGeolocationMeasurer())
		mStatusesContainer->AddWidget(make_unique<GeolocationStatus>(move(geoMeasurer)));

	if (const auto rlPointTrackingService = viewer->GetRlPointTrackingService())
		mStatusesContainer->AddWidget(make_unique<RlPointTrackingStatus>(viewer));
}
