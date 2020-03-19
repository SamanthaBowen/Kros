#include "StatusWindow.hpp"

#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>

using namespace std;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Statuses;

namespace
{
	constexpr Color FromRgb(Rgb<float> relative)
	{
		return
			{
				relative.R,
				relative.G,
				relative.B
			};
	}

	constexpr auto Grey = FromRgb(Rgb<uint8_t>(0x80, 0x80, 0x80));
}

StatusWindow::StatusWindow() :
	MinimalWindow("Status Window", Grey),
	mStatusesContainer(make_unique<LinearContainer>(DirectionSpec::NextLine)),
	mClock(mStatusesContainer->AddWidgetUnowned(make_unique<ClockStatus>()))
{
	SetInnerWidget(mStatusesContainer.get());
}
