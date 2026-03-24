/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "ActivityManagementWindow.hpp"

#include <Kros/XrUi/Reference/Colors.hpp>

#include "ActivityWindowStub.hpp"
#include "Station.hpp"

using namespace std;
using namespace std::chrono;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::Sdk::Simulator::Mockups;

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
