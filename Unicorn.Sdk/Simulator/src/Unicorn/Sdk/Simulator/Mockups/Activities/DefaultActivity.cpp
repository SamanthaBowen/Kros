#include "DefaultActivity.hpp"

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Activities;
using namespace Unicorn::Sdk::Simulator::Reference;

DefaultActivity::DefaultActivity(ActivityIntent intent) :
	Activity("Error: No Activity", Grey, move(intent)),
	mLabel(make_unique<Label>())
{
	mLabel->SetValue("Error" "\n" "There is no supported activity for the intented resource.");

	SetWidget(mLabel.get());
}
