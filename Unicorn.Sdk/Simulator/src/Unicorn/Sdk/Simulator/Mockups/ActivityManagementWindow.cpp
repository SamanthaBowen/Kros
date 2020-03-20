#include "ActivityManagementWindow.hpp"

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

#include "ActivityWindowStub.hpp"
#include "Station.hpp"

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

ActivityManagementWindow::ActivityManagementWindow(Station *station) :
	MinimalWindow("Activity Management Window", Grey),
	mStation(station),
	mWindowStubsContainer(AddWidgetUnowned(make_unique<LinearContainer>(DirectionSpec::NextLine))),
	mCreateWindowButton
	(
		AddWidgetUnowned
		(
			make_unique<ProcedureButton>
			(
				"Create Window Button",
				bind((ActivityWindow* (Station::*)())(&Station::CreateActivityWindow), mStation)
			)
		)
	)
{
	mCreateWindowButton->SetFaceWidget(make_unique<Label>("l", "Create Window"));
}

void ActivityManagementWindow::AddActivityWindow(ActivityWindow *window)
{
	auto stub = make_unique<ActivityWindowStub>(window);
	mWindowStubsByWindow.emplace(window, stub.get());

	mWindowStubsContainer->AddWidget(move(stub));
}

void ActivityManagementWindow::RemoveActivityWindow(ActivityWindow *window)
{
	const auto stub = mWindowStubsByWindow.at(window);
	mWindowStubsByWindow.erase(window);

	mWindowStubsContainer->RemoveWidget(stub);
}
