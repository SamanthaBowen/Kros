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

#include "FpsSign.hpp"

#include <string>

#include "Kros/XrUi/Sources/FramePolledPropertySource.hpp"

using namespace std;
using namespace boost::units;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Playgrounds;
using namespace Kros::Sdk::Simulator::Viewers;

FpsSign::FpsSign(SimulatorViewer *viewer) :
	Label
	(
		"FPS Sign",
		shared_ptr<Source<utf8>>(nullptr)
	)
{
	SetSource
	(
		make_shared<FramePolledPropertySource<utf8>>
		(
			[viewer]() -> utf8
			{
				return
					"          Framerate: " + std::to_string(viewer->GetCurrentFramerate()/si::hertz) + " fps" "\n"
					" RL Video Framerate: " + std::to_string(viewer->GetRlVideoFramerate()/si::hertz) + " fps" "\n"
					"RL Render Framerate: " + std::to_string(viewer->GetRlRenderFramerate()/si::hertz) + " fps" "\n"
					"   RL Video Latency: " + std::to_string(viewer->GetRlVideoLatency()/si::seconds) + " s";
			},
			nullptr
		)
	);

	//SetSize(0.25, 0.25, 0.05);
	SetAlignment(Layout::Alignment::TextStartCenter);
}
