#include "LayerPreview.hpp"

#include "Unicorn/Xr/Root.hpp"
#include "Unicorn/Xr/Styling/SolidColorMaterial.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;

LayerPreview::LayerPreview() :
	mCube(AddChildUnowned(make_unique<Cube>(GetSize(), SolidColorMaterial(Color(0, 0, 0)))))
{
	mViewers.connect_added
	(
		[this](auto viewer)
		{
			if (mLayer)
				mLayerViewerRegistrations.emplace(viewer, mLayer->RegisterViewer(viewer));
		}
	);

	mViewers.connect_removed
	(
		[this](auto viewer)
		{
			if (mLayer)
				mLayerViewerRegistrations.erase(viewer);
		}
	);
}

LayerPreview::~LayerPreview()
{
	if (const auto root = GetRoot())
		root->RemoveLayerPreview(this);
}

shared_ptr<Layer> LayerPreview::GetLayer() const
{
	return mLayer;
}

void LayerPreview::SetLayer(shared_ptr<Layer> layer)
{
	const auto oldLayer = exchange(mLayer, move(layer));

	if (oldLayer != mLayer)
	{
		if (oldLayer)
			mLayerViewerRegistrations.clear();

		if (mLayer)
		{
			for (const auto viewer : mViewers)
				mLayerViewerRegistrations.emplace(viewer, mLayer->RegisterViewer(viewer));
		}

		// Set Material
		if (!mLayer)
			mCube->SetMaterial(SolidColorMaterial(Color(0, 0, 0)));
	}
}

registration<Viewer *> LayerPreview::RegisterViewer(Viewer *viewer)
{
	return mViewers.insert(viewer);
}

void LayerPreview::Prerender(const View *view)
{
	if (mLayer and view)
	{
		mCube->SetMaterial(SolidColorMaterial(Color(1, 0.5, 0.25)));
		// TODO: ...
	}
	else
		mCube->SetMaterial(SolidColorMaterial(Color(0, 0, 0)));
}

void LayerPreview::HandleRootChanged(Root *oldRoot, Root *newRoot)
{
	if (oldRoot)
		return oldRoot->RemoveLayerPreview(this);

	if (newRoot)
		return newRoot->AddLayerPreview(this);
}

void LayerPreview::HandleSizeChanged(const vec<Length, 3> &oldSize, const vec<Length, 3> &newSize)
{
	mCube->SetSize(newSize);
}
