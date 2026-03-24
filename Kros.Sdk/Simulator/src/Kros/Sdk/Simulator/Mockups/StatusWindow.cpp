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

#include "StatusWindow.hpp"

#include <Kros/XrUi/Reference/Colors.hpp>

#include "Kros/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

#include "Statuses/GeolocationStatus.hpp"
#include "Statuses/RlPointTrackingStatus.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Statuses;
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
