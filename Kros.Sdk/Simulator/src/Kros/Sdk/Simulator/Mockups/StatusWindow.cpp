#include "StatusWindow.hpp"

#include "Kros/Sdk/Simulator/Reference/Colors.hpp"
#include "Kros/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

#include "Statuses/GeolocationStatus.hpp"
#include "Statuses/RlPointTrackingStatus.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Statuses;
using namespace Kros::Sdk::Simulator::Reference;
using namespace Kros::Sdk::Simulator::Viewers;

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
