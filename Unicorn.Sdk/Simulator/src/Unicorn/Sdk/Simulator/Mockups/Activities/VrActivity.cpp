#include "VrActivity.hpp"

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Sdk::Simulator::Mockups::Activities;
using namespace Unicorn::Sdk::Simulator::Reference;

VrActivity::VrActivity(ActivityIntent intent) :
	Activity("VR", LimeGreen, move(intent)),
	mLayerPreview(make_unique<LayerPreview>())
{
	SetWidget(mLayerPreview.get());
}
