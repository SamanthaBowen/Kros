#include "VrActivity.hpp"

#include <Unicorn/Xr/Layers/SolidColorLayer.hpp>
#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

#include <Unicorn/Xr/Layers/RlLayer.hpp>
#include "Unicorn/Sdk/Simulator/RlCameraSet.hpp"

using namespace std;

using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Xr::Layers;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Sdk::Simulator::Mockups::Activities;
using namespace Unicorn::Sdk::Simulator::Reference;

VrActivity::VrActivity(ActivityIntent intent) :
	Activity("VR", LimeGreen, move(intent)),
	mLayerPreview(make_unique<LayerPreview>())
{
	SetWidget(mLayerPreview.get());

	//mLayerPreview->SetLayer(make_shared<SolidColorLayer>(Colora(0, 0, 1, 0.5), Video::PixelImageEncoding::R8G8B8A8));
}

void VrActivity::HandleWindowChanged(ActivityWindow *oldWindow, ActivityWindow *newWindow)
{
	const auto viewer = newWindow->GetStation()->GetViewer();

	auto rlCameraSet = RlCameraSet::FromStereo("/dev/video2", RlCameraSet::OpticsConfigType::Stereolabs);
	auto rlLayer = make_shared<RlLayer>(viewer->GetSpace(), move(rlCameraSet).GetSource(), move(rlCameraSet).GetOptics());

	mLayerPreview->SetLayer(move(rlLayer));
}
