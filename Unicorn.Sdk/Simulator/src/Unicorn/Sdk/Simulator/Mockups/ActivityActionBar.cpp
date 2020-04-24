#include "ActivityActionBar.hpp"

#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;

ActivityActionBar::ActivityActionBar() :
	Section("Activity Action Bar"),
	mContainer(SetInnerWidgetUnowned(make_unique<LinearContainer>(DirectionSpec::Next)))
{
	auto fileButton = make_unique<ProcedureButton>("File Button");
	fileButton->SetFaceWidget(make_unique<Label>("fl", "File"));
	auto viewButton = make_unique<ProcedureButton>("View Button");
	viewButton->SetFaceWidget(make_unique<Label>("vl", "View"));
	auto editButton = make_unique<ProcedureButton>("Edit Button");
	editButton->SetFaceWidget(make_unique<Label>("el", "Edit"));
	
	mContainer->AddWidget(move(fileButton));
	mContainer->AddWidget(move(viewButton));
	mContainer->AddWidget(move(editButton));
}
