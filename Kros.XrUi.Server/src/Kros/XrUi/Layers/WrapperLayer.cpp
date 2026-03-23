#include "WrapperLayer.hpp"

using namespace std;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Layers;

WrapperLayer::WrapperLayer()
{
}

WrapperLayer::WrapperLayer(shared_ptr<Layer> innerLayer) :
	mInnerLayer(move(innerLayer))
{
}

shared_ptr<Layer> WrapperLayer::GetInnerLayer()
{
	return mInnerLayer;
}

void WrapperLayer::SetInnerLayer(shared_ptr<Layer> innerLayer)
{
	if (mInnerLayer != innerLayer)
	{
		mViewerRegistrations.clear();

		mInnerLayer = move(innerLayer);

		if (mInnerLayer)
		{
			GetViewers().visit_all
			(
				[this](const auto& viewer)
				{
					mViewerRegistrations.emplace(viewer, mInnerLayer->RegisterViewer(viewer));
				}
			);
		}
	}
}

LayerFrame WrapperLayer::Render(const Viewer *viewer)
{
	if (mInnerLayer)
		return mInnerLayer->Render(viewer);
	else
	{
		LayerFrame frame(viewer->GetSpace());

		for (const auto &view : viewer->GetViews())
			frame.SetViewImage(view, LayerViewImage());

		return frame;
	}
}

void WrapperLayer::HandleViewerAdded(Viewer *viewer)
{
	if (mInnerLayer)
		mViewerRegistrations.emplace(viewer, mInnerLayer->RegisterViewer(viewer));
}

void WrapperLayer::HandleViewerRemoved(Viewer *viewer)
{
	mViewerRegistrations.erase(viewer);
}
