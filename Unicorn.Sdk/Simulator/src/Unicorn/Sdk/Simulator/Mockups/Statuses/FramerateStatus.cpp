#include "FramerateStatus.hpp"

#include <boost/units/systems/si/frequency.hpp>
#include <boost/units/systems/si/time.hpp>
#include <Unicorn/Xr/Sources/FramePolledPropertySource.hpp>
#include <Unicorn/Xr/Widgets/Features/ScalarField.hpp>

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

using namespace std;
using namespace boost::units;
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

FramerateStatus::FramerateStatus(SimulatorViewer *viewer) :
	StatusSection("Framerate Status", Tomato),
	mGrid(make_unique<Grid2dContainer>())
{
	// TODO: Have Features that accept measurement sources like frequency.

	{
		auto currentFramerateSource =
			make_shared<FramePolledPropertySource<double>>([viewer]() { return viewer->GetCurrentFramerate() / si::hertz; });
		/*
		auto arPossibleFramerateSource =
			make_shared<FramePolledPropertySource<utf8>>([viewer]() { return std::to_string(viewer->GetArPossibleFramerate()/si::hertz) + " fps"; });
		auto arActualFramerateSource =
			make_shared<FramePolledPropertySource<utf8>>([viewer]() { return std::to_string(viewer->GetArActualFramerate()/si::hertz) + " fps"; });
		auto arLatencySource =
			make_shared<FramePolledPropertySource<utf8>>([viewer]() { return std::to_string(viewer->GetArLatency()/si::seconds) + " s"; });
		*/

		// TODO: Have GridContainers use Styling::Gravity/GravitySpec instead of Layout::Alignment.
		mGrid->AddWidget(make_unique<Label>("Current Framerate: "), { 0, 0 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<ScalarField>(move(currentFramerateSource), 1.), { 1, 0 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>(" fps"), { 2, 0 }, Layout::Alignment::TextStartCenter);
		/*
		mGrid->AddWidget(make_unique<Label>("AR Possible Framerate: "), { 0, 1 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>(move(arPossibleFramerateSource)), { 1, 1 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>("AR Actual Framerate: "), { 0, 2 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>(move(arActualFramerateSource)), { 1, 2 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>("AR Latency: "), { 0, 3 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>(move(arLatencySource)), { 1, 3 }, Layout::Alignment::TextEndCenter);
		*/
	}

	SetInnerWidget(mGrid.get());
}
