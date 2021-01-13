#include "RlPointTrackingStatus.hpp"

#include <Kros/XrUi/Sources/PropertySource.hpp>
#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Features/CheckBoxButton.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>

#include "Kros/Sdk/Simulator/Reference/Colors.hpp"
#include "Kros/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Statuses;
using namespace Kros::Sdk::Simulator::Reference;
using namespace Kros::Sdk::Simulator::Viewers;

RlPointTrackingStatus::RlPointTrackingStatus(SimulatorViewer *viewer) :
	StatusSection("RL Point Tracking Status", Black),
	mService(viewer->GetRlPointTrackingService())
{
	auto container = make_unique<LinearContainer>(DirectionSpec::Next);

	{
		auto label = make_unique<Label>("l", "Tracking QR Codes");

		auto button =
			make_unique<CheckBoxButton>
			(
				make_shared<PropertySource<bool>>
				(
					bind(&RlPointTrackingService::GetIsEnabled, mService.get()),
					bind(&RlPointTrackingService::SetIsEnabled, mService.get(), _1),
					[service { mService.get() }](auto &&handler)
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
