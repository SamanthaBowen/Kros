#define BOOST_BIND_NO_PLACEHOLDERS

#include "Layer.hpp"

#include <functional>

using namespace std;
using namespace std::placeholders;
using namespace cupl;
using namespace Kros::Utils;
using namespace Kros::XrUi;

Layer::Layer()
{
	mViewers.connect_added(bind(&Layer::OnViewerAdded, this, _1));
	mViewers.connect_removed(bind(&Layer::OnViewerRemoved, this, _1));
}

const registry_set<Viewer *> &Layer::GetViewers()
{
	return mViewers;
}

registration<Viewer *> Layer::RegisterViewer(Viewer *viewer)
{
	return mViewers.insert(viewer);
}

void Layer::OnViewerAdded(Viewer *viewer)
{
	mViewRemovedConnections.emplace(viewer, viewer->AddViewRemovedHandler(bind(&Layer::HandleViewRemoved, this, _1)));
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
