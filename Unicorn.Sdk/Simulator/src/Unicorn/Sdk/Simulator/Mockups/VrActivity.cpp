#include "VrActivity.hpp"

#include <Unicorn/Xr/Reference/Metric.hpp>
#include <Unicorn/Xr/Widgets/Containers/FilledContainer.hpp>

#include <Unicorn/Xr/Layers/SolidColorLayer.hpp>
#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

#include <Unicorn/Xr/Layers/RlLayer.hpp>
#include "Unicorn/Sdk/Simulator/RlCameraSet.hpp"

using namespace std;

using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Xr::Layers;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Reference;

VrActivity::VrActivity(ActivityIntent intent) :
	Activity("VR", LimeGreen, move(intent)),
	mLayer(make_shared<SolidColorLayer>(Colora(0, 0, 1, 0.5), Video::PixelImageEncoding::R8G8B8A8)),
	mLayerPreview(make_unique<LayerPreview>()),
	mIsFullspace(false)
{
	mLayerPreview->SetSize(16*cm, 16*cm, 1*cm);

	// HACK: This lets us get around not being able to set the size when Window wants to not use manual sizing.
	SetWidget(make_unique<FilledContainer>(mLayerPreview.get()));

	mLayerPreview->SetLayer(mLayer);
}

bool VrActivity::GetIsFullspace() const
{
	return mIsFullspace;
}

void VrActivity::SetIsFullspace(bool isFullspace)
{
	if (mIsFullspace != isFullspace)
	{
		mIsFullspace = isFullspace;

		if (const auto window = GetWindow())
		{
			if (mIsFullspace)
			{
				mLayerPreview->SetLayer(nullptr);

				if (const auto viewer = window->GetStation()->GetViewer())
					viewer->SetVrLayer(mLayer);
			}
			else
			{
				if (const auto viewer = window->GetStation()->GetViewer())
					viewer->SetVrLayer(nullptr);

				mLayerPreview->SetLayer(mLayer);
			}
		}
	}
}

void VrActivity::HandleWindowChanged(ActivityWindow *oldWindow, ActivityWindow *newWindow)
{
	const auto oldViewer = oldWindow ? oldWindow->GetStation()->GetViewer() : nullptr;
	const auto newViewer = newWindow ? newWindow->GetStation()->GetViewer() : nullptr;

	if (mIsFullspace)
	{
		if (oldViewer)
			oldViewer->SetVrLayer(nullptr);

		if (newViewer)
			newViewer->SetVrLayer(mLayer);
	}

	/*
	const auto viewer = newWindow->GetStation()->GetViewer();

	auto rlCameraSet = RlCameraSet::FromStereo("/dev/video2", RlCameraSet::OpticsConfigType::Stereolabs);
	auto rlLayer = make_shared<RlLayer>(viewer->GetSpace(), move(rlCameraSet).GetSource(), move(rlCameraSet).GetOptics());

	mLayerPreview->SetLayer(move(rlLayer));
	*/
}
