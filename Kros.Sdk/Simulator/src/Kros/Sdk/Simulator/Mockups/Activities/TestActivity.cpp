#include "TestActivity.hpp"

#include "Kros/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Activities;
using namespace Kros::Sdk::Simulator::Reference;

TestActivity::TestActivity(ActivityIntent intent, unique_ptr<Widget> widget) :
	Activity("Test", Grey, move(intent), move(widget))
{
}
