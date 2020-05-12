#include "VoxelDrawingActivity.hpp"

#include <Unicorn/Xr/Reference/Metric.hpp>

#include "Unicorn/Sdk/Simulator/Actions/Edit.hpp"
#include "Unicorn/Sdk/Simulator/Actions/Misc.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/VoxelCanvas/Canvas.hpp"
#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Activities;
using namespace Unicorn::Sdk::Simulator::Reference;

VoxelDrawingActivity::VoxelDrawingActivity(ActivityIntent intent) :
	Activity("New Voxel Drawing", WebViolet, move(intent))
{
	auto canvas = make_unique<VoxelCanvas::Canvas>();
	SetWidget(move(canvas));

	AddActionSet(Actions::File::ActionSet);
	AddActionSet(Actions::Edit::ActionSet);
}
