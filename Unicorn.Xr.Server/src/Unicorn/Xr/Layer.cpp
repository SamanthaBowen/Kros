#define BOOST_BIND_NO_PLACEHOLDERS

#include "Layer.hpp"

#include <functional>

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Xr;

LayerFrame Layer::Render(const Viewer *viewer)
{
	LayerFrame frame(viewer->GetSpace());

	for (const auto view : viewer->GetViews())
		frame.SetViewImage(view, Render(view));

	return frame;
}

void Layer::HandleViewerAdded(Viewer *viewer)
{
	mViewAddedConnections.emplace(viewer, viewer->AddViewAddedHandler(bind(&Layer::HandleViewAdded, this, _1)));
	//mViewAddedConnections.emplace(viewer, viewer->AddViewAddedHandler([this] (const View *view) { HandleViewAdded(view); }));

	for (const auto view : viewer->GetViews())
		HandleViewAdded(view);
}

void Layer::HandleViewerRemoved(Viewer *viewer)
{	
	for (const auto view : viewer->GetViews())
		HandleViewRemoved(view);
}
