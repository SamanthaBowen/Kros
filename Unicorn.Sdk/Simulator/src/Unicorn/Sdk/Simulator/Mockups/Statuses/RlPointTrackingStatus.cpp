#include "RlPointTrackingStatus.hpp"

#include <Unicorn/Xr/Sources/PropertySource.hpp>
#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/CheckBoxButton.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Statuses;
using namespace Unicorn::Sdk::Simulator::Reference;
using namespace Unicorn::Sdk::Simulator::Viewers;

RlPointTrackingStatus::RlPointTrackingStatus(SimulatorViewer *viewer) :
	StatusSection("RL Point Tracking Status", Black)
{
	auto container = make_unique<LinearContainer>(DirectionSpec::Next);

	{
		auto label = make_unique<Label>("l", "Tracking QR Codes");
		auto button = make_unique<CheckBoxButton>();

		container->AddWidget(move(label));
		container->AddWidget(move(button));
	}

	SetInnerWidget(move(container));
}
