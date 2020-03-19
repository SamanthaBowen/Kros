#include "FramerateStatus.hpp"

#include <boost/units/systems/si/frequency.hpp>
#include <boost/units/systems/si/time.hpp>
#include <Unicorn/Xr/Sources/FramePolledPropertySource.hpp>

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

using namespace std;
using namespace boost::units;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Statuses;
using namespace Unicorn::Sdk::Simulator::Reference;
using namespace Unicorn::Sdk::Simulator::Viewers;

FramerateStatus::FramerateStatus(SimulatorViewer *viewer) :
	Section("Framerate Status"),
	mLabel(make_unique<Label>())
{
	SetSpecifiedStyle
	(
		StyleSpec
		{
			{ StyleTag::Accent },
			StyleBlock
			{
				ColorStyleSpec
				{
					ColoraSpec::Unspecified,	// Foreground
					//ColoraSpec::Unspecified,	// Background
					WebOrange,					// Background	// HACK: For some reason, it won't correctly use accent color, probably because it's using the parent's accent color.
					WebOrange					// Accent
				}
			}
		}
	);

	mLabel->SetSource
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

	mLabel->SetAlignment(Layout::Alignment::TextStartCenter);
	SetInnerWidget(mLabel.get());
}
