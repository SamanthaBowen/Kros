#include "StatusWindow.hpp"

#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>

using namespace std;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Sdk::Simulator::Mockups;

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
	MinimalWindow("Unnamed Minimal Window", Grey),
	mStatusesContainer(make_unique<LinearContainer>(DirectionSpec::NextLine)),
	mTimeofdayLabel(make_unique<Label>("Time of Day Label")),
	mDateLabel(make_unique<Label>("Date Label"))
{
	SetInnerWidget(mStatusesContainer.get());
	mStatusesContainer->AddWidget(mTimeofdayLabel.get());
	mStatusesContainer->AddWidget(mDateLabel.get());

	mTimeofdayLabel->SetValue("12:00");
	mDateLabel->SetValue("Monday, 01 January 2020");
}
