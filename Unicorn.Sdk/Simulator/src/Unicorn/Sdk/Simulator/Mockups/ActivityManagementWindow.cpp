#include "ActivityManagementWindow.hpp"

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

#include "ActivityWindowStub.hpp"

using namespace std;
using namespace std::chrono;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Reference;

ActivityManagementWindow::ActivityManagementWindow() :
	MinimalWindow("Activity Management Window", Grey),
	mWindowStubsContainer(AddWidgetUnowned(make_unique<LinearContainer>(DirectionSpec::NextLine))),
	mCreateWindowButton(AddWidgetUnowned(make_unique<ProcedureButton>("Create Window Button")))
{
	mCreateWindowButton->SetFaceWidget(make_unique<Label>("l", "Create Window"));
}

void ActivityManagementWindow::AddActivityWindow(ActivityWindow *window)
{
	mWindowStubsContainer->AddWidget(make_unique<ActivityWindowStub>(window));
}
