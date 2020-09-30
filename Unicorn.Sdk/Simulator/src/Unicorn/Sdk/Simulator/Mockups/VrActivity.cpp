#include "VrActivity.hpp"

#include <Unicorn/Xr/Reference/Metric.hpp>
#include <Unicorn/Xr/Widgets/Containers/FilledContainer.hpp>

using namespace std;

using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::Media;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;

using namespace Unicorn::Sdk::Simulator::Mockups;

VrActivity::VrActivity(utf8 title, Color accentColor, ActivityIntent intent, shared_ptr<Layer> layer) :
	Activity(move(title), accentColor, move(intent)),
	mLayer(move(layer)),
	mLayerPreview(make_unique<LayerPreview>()),
	mIsFullspace(false)
{
	mLayerPreview->SetSize(16*cm, 16*cm, 1*cm);

	// HACK: This lets us get around not being able to set the size when Window wants to not use manual sizing.
	SetWidget(make_unique<FilledContainer>(mLayerPreview.get()));

	mLayerPreview->SetLayer(mLayer);

	mWindowChangedConnection =
		AddWindowChangedHandler
		(
			[this](ActivityWindow *oldWindow, ActivityWindow *newWindow)
			{
				const auto oldViewer = oldWindow ? oldWindow->GetStation()->GetViewer() : nullptr;
				const auto newViewer = newWindow ? newWindow->GetStation()->GetViewer() : nullptr;

				if (mIsFullspace)
				{
					if (oldViewer)
						oldViewer->SetVrFullspaceActivity(nullptr);

					if (newViewer)
						newViewer->SetVrFullspaceActivity(this);
				}
			}
		);
}

VrActivity::~VrActivity()
{
	SetIsFullspace(false);
}

shared_ptr<Layer> VrActivity::GetLayer()
{
	return mLayer;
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
				mLayerPreview->SetSpecifiedIsPresented(false);
				mLayerPreview->SetLayer(nullptr);

				if (const auto viewer = window->GetStation()->GetViewer())
					viewer->SetVrFullspaceActivity(this);
			}
			else
			{
				if (const auto viewer = window->GetStation()->GetViewer())
					viewer->SetVrFullspaceActivity(nullptr);

				mLayerPreview->SetLayer(mLayer);
				mLayerPreview->SetSpecifiedIsPresented(true);
			}
		}
	}
}
