#include "ActivityManagementWindow.hpp"

#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>

using namespace std;
using namespace std::chrono;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Sources;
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

ActivityManagementWindow::ActivityManagementWindow() :
	MinimalWindow("Activity Management Window", Grey),
	mWindowStubsContainer(AddWidgetUnowned(make_unique<LinearContainer>(DirectionSpec::NextLine))),
	mCreateWindowButton(AddWidgetUnowned(make_unique<ProcedureButton>("Create Window Button")))
{
	mCreateWindowButton->SetFaceWidget(make_unique<Label>("l", "Create Window"));
}
