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

#include "RlPointTrackingStatus.hpp"

#include <Kros/XrUi/Reference/Colors.hpp>
#include <Kros/XrUi/Sources/PropertySource.hpp>
#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Features/CheckBoxButton.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>

#include "Kros/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Statuses;
using namespace Kros::Sdk::Simulator::Viewers;

RlPointTrackingStatus::RlPointTrackingStatus(SimulatorViewer *viewer) :
	StatusSection("RL Point Tracking Status", Black),
	mService(viewer->GetRlPointTrackingService())
{
	auto container = make_unique<LinearContainer>(DirectionSpec::Next);

	{
		auto label = make_unique<Label>("l", "Scanning QR Codes");

		auto button =
			make_unique<CheckBoxButton>
			(
				make_shared<PropertySource<bool>>
				(
					bind(&RlPointTrackingService::GetIsEnabled, mService.get()),
					bind(&RlPointTrackingService::SetIsEnabled, mService.get(), _1),
					[service { mService.get() }](auto&& handler)
					{
						return service->AddIsEnabledChangedHandler(std::move(handler));
					}
				)
			);

		container->AddWidget(move(label));
		container->AddWidget(move(button));
	}

	SetInnerWidget(move(container));
}

RlPointTrackingStatus::~RlPointTrackingStatus()
{
}
