#include "FpsSign.hpp"

#include <string>

#include "Unicorn/Xr/Flow/ContentAlignment.hpp"
#include "Unicorn/Xr/Sources/FramePolledPropertySource.hpp"

using namespace std;
using namespace boost::units;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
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
					"            FPS: " + std::to_string(viewer->GetAverageFps()) + "\n"
					"AR Possible FPS: " + std::to_string(viewer->GetArPossibleFps()) + "\n"
					"  AR Actual FPS: " + std::to_string(viewer->GetArActualFps()) + "\n"
					"    AR Latency : " + std::to_string(viewer->GetArLatency()/si::seconds) + " s";
			},
			nullptr
		)
	);

	//SetSize(0.25, 0.25, 0.05);
	SetAlignment(ContentAlignment::TextStart);
}
