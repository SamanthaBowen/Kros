#include "EmailActivity.hpp"

#include "Unicorn/Sdk/Simulator/Actions/Edit.hpp"
#include "Unicorn/Sdk/Simulator/Actions/Misc.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/EmailPanel.hpp"
#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Activities;
using namespace Unicorn::Sdk::Simulator::Reference;

EmailActivity::EmailActivity(ActivityIntent intent) :
	Activity("New Email Draft", Tomato, move(intent), make_unique<EmailPanel>())
{
	AddActionSet(Actions::File::ActionSet);
	AddActionSet(Actions::View::ActionSet);
	AddActionSet(Actions::Edit::ActionSet);
	AddActionSet(Actions::Connect::ActionSet);
}
