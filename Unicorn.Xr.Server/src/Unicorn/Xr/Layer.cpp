#define BOOST_BIND_NO_PLACEHOLDERS

#include "Layer.hpp"

#include <functional>

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Utils;
using namespace Unicorn::Xr;

Layer::Layer()
{
	mViewers.connect_added(bind(&Layer::OnViewerAdded, this, _1));
	mViewers.connect_removed(bind(&Layer::OnViewerRemoved, this, _1));
}

registration<Viewer *> Layer::RegisterViewer(Viewer *viewer)
{
	return mViewers.insert(viewer);
}

void Layer::OnViewerAdded(Viewer *viewer)
{
	mViewAddedConnections.emplace(viewer, viewer->AddViewAddedHandler(bind(&Layer::HandleViewAdded, this, _1)));

	HandleViewerAdded(viewer);

	for (const auto view : viewer->GetViews())
		HandleViewAdded(view);
}

void Layer::OnViewerRemoved(Viewer *viewer)
{
	mViewAddedConnections.erase(viewer);

	for (const auto view : viewer->GetViews())
		HandleViewRemoved(view);

	HandleViewerRemoved(viewer);
}
