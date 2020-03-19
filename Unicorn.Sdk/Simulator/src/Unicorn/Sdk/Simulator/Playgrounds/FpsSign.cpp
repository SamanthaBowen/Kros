#include "FpsSign.hpp"

#include <string>

#include "Unicorn/Xr/Sources/FramePolledPropertySource.hpp"

using namespace std;
using namespace boost::units;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Playgrounds;
using namespace Unicorn::Sdk::Simulator::Viewers;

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
					"            Framerate: " + std::to_string(viewer->GetAverageFramerate()/si::hertz) + " fps" "\n"
					"AR Possible Framerate: " + std::to_string(viewer->GetArPossibleFramerate()/si::hertz) + " fps" "\n"
					"  AR Actual Framerate: " + std::to_string(viewer->GetArActualFramerate()/si::hertz) + " fps" "\n"
					"           AR Latency: " + std::to_string(viewer->GetArLatency()/si::seconds) + " s";
			},
			nullptr
		)
	);

	//SetSize(0.25, 0.25, 0.05);
	SetAlignment(Layout::Alignment::TextStartCenter);
}
