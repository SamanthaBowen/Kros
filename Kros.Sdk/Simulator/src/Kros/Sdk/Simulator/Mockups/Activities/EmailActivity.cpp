#include "EmailActivity.hpp"

#include "Kros/Sdk/Simulator/Actions/Edit.hpp"
#include "Kros/Sdk/Simulator/Actions/Misc.hpp"
#include "Kros/Sdk/Simulator/Mockups/EmailPanel.hpp"
#include "Kros/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Activities;
using namespace Kros::Sdk::Simulator::Reference;

EmailActivity::EmailActivity(ActivityIntent intent) :
	Activity("New Email Draft", Tomato, move(intent), make_unique<EmailPanel>())
{
	AddActionSet(Actions::File::ActionSet);
	AddActionSet(Actions::View::ActionSet);
	AddActionSet(Actions::Edit::ActionSet);
	AddActionSet(Actions::Connect::ActionSet);
}
