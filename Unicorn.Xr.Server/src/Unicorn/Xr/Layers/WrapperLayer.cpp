#include "WrapperLayer.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Layers;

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
			for (const auto &viewer : GetViewers())
				mViewerRegistrations.emplace(viewer, mInnerLayer->RegisterViewer(viewer));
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
