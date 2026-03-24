/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "LayerPreview.hpp"

#include "Kros/XrUi/Compositor.hpp"
#include "Kros/XrUi/Root.hpp"
#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"
#include "Kros/XrUi/Scenes/Materials/SolidColorMaterial.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace boost::signals2;
using namespace cupl;

using namespace Kros::Utils;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Aux::Media;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Widgets;

namespace
{
	struct ViewInfo
	{
		DynamicImageHandle Texture;
		RenderTargetHandle RenderTarget;
	};
}

class LayerPreview::ViewerInfo
{
	public:
		registration<Viewer *> LayerRegistration;

		ViewerInfo(Viewer *viewer, Video::PixelImageEncoding imageEncoding);

		Compositor &GetCompositor();
		const ImageHandle& GetTexture(const View *view);
		void UpdateViews();
	private:
		Viewer *mViewer;
		Video::PixelImageEncoding mImageEncoding;
		scoped_connection mViewAddedConnection;
		unordered_map<const View *, ViewInfo> mViews;
		Compositor mCompositor;

		void UpdateView(const View *view);
		void HandleViewAdded(const View *view);
};

LayerPreview::ViewerInfo::ViewerInfo(Viewer *viewer, Video::PixelImageEncoding imageEncoding) :
	mViewer(viewer),
	mImageEncoding(imageEncoding),
	mViewAddedConnection(mViewer->AddViewAddedHandler(bind(&ViewerInfo::HandleViewAdded, this, _1)))
{
	for (const auto &view : mViewer->GetViews())
		HandleViewAdded(view);
}

Compositor &LayerPreview::ViewerInfo::GetCompositor()
{
	return mCompositor;
}

const ImageHandle& LayerPreview::ViewerInfo::GetTexture(const View *view)
{
	return mViews.at(view).Texture;
}

void LayerPreview::ViewerInfo::UpdateViews()
{
	for (const auto &view : mViewer->GetViews())
		UpdateView(view);
}

void LayerPreview::ViewerInfo::UpdateView(const View *view)
{
	auto& viewTexture = mViews.at(view).Texture;
	auto& viewRenderTarget = mViews.at(view).RenderTarget;

	const ImageFormat format
	{
		mImageEncoding,
		ImageShape
		{
			ImageType::_2d,
			XY1(view->GetRecommendedImageResolution()),
			view->GetImageArraySize()
		},
		view->GetImageMipmapCount()
	};

	if (!viewTexture or (viewTexture.GetFormat() != format))
	{
		viewRenderTarget = nullptr;
		viewTexture = Renderer::GetInstance()->MakeDynamicImage(format, true, true);
		viewRenderTarget = Renderer::GetInstance()->MakeRenderTarget(viewTexture);

		mCompositor.SetViewRenderTarget(view, viewRenderTarget);
	}
}

void LayerPreview::ViewerInfo::HandleViewAdded(const View *view)
{
	mViews.emplace(piecewise_construct, make_tuple(view), make_tuple());
	UpdateView(view);
}

LayerPreview::LayerPreview(Video::PixelImageEncoding imageEncoding) :
	mImageEncoding(imageEncoding),
	mCube(AddChildUnowned(make_unique<Cube>(GetSize(), SolidColorMaterial(Color(0, 0, 0))))),
	mPreviewTextureUnitView(mPreviewMaterial.GetTextureUnitView()),
	mPreviewSampler(Renderer::GetInstance()->MakeSampler(Sampler {}))
{
	mPreviewTextureUnitView->SetSampler(mPreviewSampler);

	mViewers.connect_added
	(
		[this](auto viewer)
		{
			mViewerInfos.emplace(viewer, make_unique<ViewerInfo>(viewer, mImageEncoding));

			if (mLayer)
				mViewerInfos.at(viewer)->LayerRegistration = mLayer->RegisterViewer(viewer);
		}
	);

	mViewers.connect_removed
	(
		[this](auto viewer)
		{
			mViewerInfos.erase(viewer);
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
		{
			mViewers.visit_all
			(
				[this](const auto& viewer)
				{
					mViewerInfos.at(viewer)->LayerRegistration.reset();
				}
			);
		}

		if (mLayer)
		{
			mViewers.visit_all
			(
				[this](const auto& viewer)
				{
					mViewerInfos.at(viewer)->LayerRegistration = mLayer->RegisterViewer(viewer);
				}
			);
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

void LayerPreview::Prerender(nullptr_t np)
{
	mCube->SetMaterial(SolidColorMaterial(Color(0, 0, 0)));
}

void LayerPreview::Prerender(const Viewer *viewer)
{
	if (mLayer and viewer)
	{
		vector<LayerFrame> frames;
		frames.reserve(1);
		frames.push_back(mLayer->Render(viewer));

		mViewerInfos.at(viewer)->UpdateViews();
		mViewerInfos.at(viewer)->GetCompositor().Render(move(frames));
	}
}

void LayerPreview::Prerender(const View *view)
{
	if (mLayer and view)
	{
		mPreviewTextureUnitView->SetTexture(mViewerInfos.at(view->GetViewer())->GetTexture(view));
		mCube->SetMaterial(mPreviewMaterial);
	}
	else
		Prerender(nullptr);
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
