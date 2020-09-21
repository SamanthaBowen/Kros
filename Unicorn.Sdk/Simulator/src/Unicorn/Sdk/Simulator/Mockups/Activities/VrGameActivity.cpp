#include "VrGameActivity.hpp"

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/VrGame/VrGameLayer.hpp"

using namespace std;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Activities;
using namespace Unicorn::Sdk::Simulator::Mockups::VrGame;
using namespace Unicorn::Sdk::Simulator::Reference;

VrGameActivity::VrGameActivity(ActivityIntent intent) :
	VrActivity("VR Game", LimeGreen, intent, make_shared<VrGameLayer>())
{
}
