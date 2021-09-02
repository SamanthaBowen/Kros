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
