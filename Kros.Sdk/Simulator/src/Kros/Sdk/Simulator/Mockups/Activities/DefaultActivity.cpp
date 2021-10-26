#include "DefaultActivity.hpp"

#include <Kros/XrUi/Reference/Colors.hpp>

using namespace std;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Activities;

DefaultActivity::DefaultActivity(ActivityIntent intent) :
	Activity("Error: No Activity", Grey, move(intent)),
	mLabel(make_unique<Label>())
{
	mLabel->SetValue("Error" "\n" "There is no supported activity for the intented resource.");

	SetWidget(mLabel.get());
}
