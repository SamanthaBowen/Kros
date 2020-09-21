#include "LayerPreview.hpp"

#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgreTextureManager.h>

#include "Unicorn/Xr/Compositor.hpp"
#include "Unicorn/Xr/Root.hpp"
#include "Unicorn/Xr/detail/OgreMediaConvert.hpp"
#include "Unicorn/Xr/Styling/SolidColorMaterial.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace boost::signals2;

using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::Media;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;

class LayerPreview::ViewerInfo
{
	public:
		registration<Viewer *> LayerRegistration;

		ViewerInfo(Viewer *viewer, Video::PixelImageEncoding imageEncoding);

		Compositor &GetCompositor();
		const shared_ptr<Ogre::Texture> &GetTexture(const View *view);
		void UpdateViews();
	private:
		Viewer *mViewer;
		Video::PixelImageEncoding mImageEncoding;
		scoped_connection mViewAddedConnection;
		unordered_map<const View *, shared_ptr<Ogre::Texture>> mViewTextures;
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

const shared_ptr<Ogre::Texture> &LayerPreview::ViewerInfo::GetTexture(const View *view)
{
	return mViewTextures.at(view);
}

void LayerPreview::ViewerInfo::UpdateViews()
{
	for (const auto &view : mViewer->GetViews())
		UpdateView(view);
}

void LayerPreview::ViewerInfo::UpdateView(const View *view)
{
	auto &viewTexture = mViewTextures.at(view);

	const auto resolution = view->GetRecommendedImageResolution();
	const auto depth = view->GetImageArraySize();
	const auto mipmapCount = view->GetImageMipmapCount();

	if 
	(
		!viewTexture or
		viewTexture->getWidth() != X(resolution) or
		viewTexture->getHeight() != Y(resolution) or
		viewTexture->getDepth() != depth or
		viewTexture->getNumMipmaps() != mipmapCount
	)
	{
		viewTexture = nullptr;

		// TODO: Come up with a unified and less ridiculous way to generate unique Ogre names.
		viewTexture =
			Ogre::TextureManager::getSingleton()
				.createManual
				(
					"Texture_" + to_string(uintptr_t(this)) + "_" + to_string(uintptr_t(view)),
					Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
					Ogre::TEX_TYPE_2D,
					X(resolution), Y(resolution), depth, mipmapCount,
					ToOgre(mImageEncoding),
					Ogre::TU_RENDERTARGET
				);

		mCompositor.SetViewRenderTarget(view, viewTexture->getBuffer()->getRenderTarget());
	}
}

void LayerPreview::ViewerInfo::HandleViewAdded(const View *view)
{
	mViewTextures.emplace(view, nullptr);
	UpdateView(view);
}

namespace
{
	shared_ptr<Ogre::Material> CreateMaterial(const void *this_)
	{
		auto material =
			Ogre::MaterialManager::getSingleton().create("Unicorn_Material_" + to_string(uintptr_t(this_)), Theme::ResourceGroupName);

		Ogre::Technique *t0 = material->getTechnique(0);
		Ogre::Pass *p0 = t0->getPass(0);

		p0->setIlluminationStage(Ogre::IS_AMBIENT);
		p0->setVertexProgram("LayerPreview_v");
		p0->setFragmentProgram("LayerPreview_f");
		p0->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
		p0->setDepthWriteEnabled(false);

		return material;
	}

	Ogre::TextureUnitState *CreateTextureUnitState(const shared_ptr<Ogre::Material> &material)
	{
		Ogre::TextureUnitState *tus =
			material->getTechnique(0)->getPass(0)->createTextureUnitState();

		tus->setTextureFiltering(Ogre::TextureFilterOptions::TFO_NONE);

		return tus;
	}
}

LayerPreview::LayerPreview(Video::PixelImageEncoding imageEncoding) :
	mImageEncoding(imageEncoding),
	mCube(AddChildUnowned(make_unique<Cube>(GetSize(), SolidColorMaterial(Color(0, 0, 0))))),
	mPreviewMaterial(CreateMaterial(this)),
	mPreviewTextureUnitState(CreateTextureUnitState(mPreviewMaterial.GetOgreMaterial()))
{
	mViewers.connect_added
	(
		[this](auto viewer)
		{
			mViewerInfos.emplace(piecewise_construct, forward_as_tuple(viewer), forward_as_tuple(viewer, mImageEncoding));

			if (mLayer)
				mViewerInfos.at(viewer).LayerRegistration = mLayer->RegisterViewer(viewer);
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
			for (const auto &viewer : mViewers)
				mViewerInfos.at(viewer).LayerRegistration.reset();
		}

		if (mLayer)
		{
			for (const auto &viewer : mViewers)
				mViewerInfos.at(viewer).LayerRegistration = mLayer->RegisterViewer(viewer);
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

		mViewerInfos.at(viewer).UpdateViews();
		mViewerInfos.at(viewer).GetCompositor().Render(move(frames));
	}
}

void LayerPreview::Prerender(const View *view)
{
	if (mLayer and view)
	{
		mPreviewTextureUnitState->setTexture(mViewerInfos.at(view->GetViewer()).GetTexture(view));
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
