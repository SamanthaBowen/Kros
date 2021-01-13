#include "ActivityManagementWindow.hpp"

#include "Kros/Sdk/Simulator/Reference/Colors.hpp"

#include "ActivityWindowStub.hpp"
#include "Station.hpp"

using namespace std;
using namespace std::chrono;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Reference;

ActivityManagementWindow::ActivityManagementWindow(Station *station) :
	MinimalWindow("Activities", Grey),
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
	mCreateWindowButton->SetFaceWidget(make_unique<Label>("l", "Launch New Activity"));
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
