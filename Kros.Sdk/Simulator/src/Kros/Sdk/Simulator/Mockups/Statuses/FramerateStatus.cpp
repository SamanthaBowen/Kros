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

#include "FramerateStatus.hpp"

#include <boost/units/systems/si/frequency.hpp>
#include <boost/units/systems/si/time.hpp>
#include <Kros/XrUi/Reference/Colors.hpp>
#include <Kros/XrUi/Sources/FramePolledPropertySource.hpp>
#include <Kros/XrUi/Widgets/Features/ScalarField.hpp>

#include "Kros/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

using namespace std;
using namespace boost::units;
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

FramerateStatus::FramerateStatus(SimulatorViewer* viewer) :
	StatusSection("Framerate Status", Tomato),
	mGrid(make_unique<Grid2dContainer>())
{
	// TODO: Have Features that accept measurement sources like frequency.

	{
		auto currentFramerateSource =
			make_shared<FramePolledPropertySource<double>>([viewer]() { return viewer->GetCurrentFramerate() / si::hertz; });
		
		/*
		auto rlVideoFramerateSource =
			make_shared<FramePolledPropertySource<double>>([viewer]() { return viewer->GetRlVideoFramerate() / si::hertz; });
		auto rlRenderFramerateSource =
			make_shared<FramePolledPropertySource<double>>([viewer]() { return viewer->GetRlRenderFramerate() / si::hertz; });
		auto rlVideoLatencySource =
			make_shared<FramePolledPropertySource<double>>([viewer]() { return viewer->GetRlVideoLatency() / si::seconds; });
		*/

		// TODO: Have GridContainers use Styling::Gravity/GravitySpec instead of Layout::Alignment.
		mGrid->AddWidget(make_unique<Label>("Current Framerate: "), { 0, 0 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<ScalarField>(move(currentFramerateSource), 1.), { 1, 0 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>(" fps"), { 2, 0 }, Layout::Alignment::TextStartCenter);
		/*
		mGrid->AddWidget(make_unique<Label>("RL Video Framerate: "), { 0, 1 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<ScalarField>(move(rlVideoFramerateSource)), { 1, 1 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>(" fps"), { 2, 1 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>("RL Render Framerate: "), { 0, 2 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<ScalarField>(move(rlRenderFramerateSource)), { 1, 2 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>(" fps"), { 2, 2 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<Label>("RL Video Latency: "), { 0, 3 }, Layout::Alignment::TextStartCenter);
		mGrid->AddWidget(make_unique<ScalarField>(move(rlVideoLatencySource)), { 1, 3 }, Layout::Alignment::TextEndCenter);
		mGrid->AddWidget(make_unique<Label>(" s"), { 2, 3 }, Layout::Alignment::TextStartCenter);
		*/
	}

	SetInnerWidget(mGrid.get());
}
