#include "TestActivity.hpp"

#include <Kros/XrUi/Reference/Colors.hpp>

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Activities;

TestActivity::TestActivity(ActivityIntent intent, unique_ptr<Widget> widget) :
	Activity("Test", Grey, move(intent), move(widget))
{
}
