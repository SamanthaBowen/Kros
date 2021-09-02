#include "UiLayer.hpp"

#include <algorithm>
#include <Kros/Utils/Casts.hpp>
#include <Kros/Utils/Memory/object_pool.hpp>

#include <OgreCamera.h>
#include <OgreHardwarePixelBuffer.h>
#include <OgreRenderTexture.h>
#include <OgreSceneManager.h>
#include <OgreTextureManager.h>
#include <OgreViewport.h>

#include "../detail/OgreConvert.hpp"
#include "../detail/OgreMediaConvert.hpp"
#include "Kros/XrUi/Widgets/LayerPreview.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;
using namespace Kros::Aux::Media;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Layers;

namespace
{
	struct ViewImageInfo
	{
		const View *View;
		Ogre::Camera *Camera;
		Video::PixelImageEncoding ImageEncoding;
		vec<size_t, 2> TextureResolution;
		shared_ptr<Ogre::GL3PlusTexture> Texture;
		Ogre::RenderTarget *RenderTarget;
		Ogre::Viewport *Viewport;

		ViewImageInfo(const class View *view, Video::PixelImageEncoding imageEncoding, Ogre::Camera *camera) :
			View(view),
			Camera(camera),
			ImageEncoding(imageEncoding),
			TextureResolution({ 1920, 1080 }),
			//TextureResolution({ 1, 1 }),
			RenderTarget(nullptr),
			Viewport(nullptr)
		{
			Update(view->GetRecommendedImageResolution());
		}

		void Update(vec<size_t, 2> imageResolution)
		{
			X(TextureResolution) = max<size_t>(X(TextureResolution), X(imageResolution));
			Y(TextureResolution) = max<size_t>(Y(TextureResolution), Y(imageResolution));

			const auto depth = View->GetImageArraySize();
			const auto mipmapCount = View->GetImageMipmapCount();

			if (!Texture or Texture->getWidth() < X(TextureResolution) or Texture->getHeight() < Y(TextureResolution))
			{
				// HACK: This should also be done in ~ViewImageInfo.
				if (Texture)
					Ogre::TextureManager::getSingleton().remove(Texture);

				Texture = nullptr;

				Texture =
					checked_dynamic_pointer_cast<Ogre::GL3PlusTexture>
					(
						Ogre::TextureManager::getSingleton()
							.createManual
							(
								"Texture_" + to_string(uintptr_t(this)) + "_" + to_string(0),
								Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
								Ogre::TEX_TYPE_2D,
								X(TextureResolution), Y(TextureResolution), depth, mipmapCount,
								ToOgre(ImageEncoding),
								Ogre::TU_RENDERTARGET
							)
					);

				RenderTarget = Texture->getBuffer()->getRenderTarget();
				RenderTarget->setAutoUpdated(false);
				RenderTarget->removeAllViewports();

				// Ogre seems to delete viewports for us.
				//if (Viewport)
				//	delete Viewport;

				Viewport = RenderTarget->addViewport(Camera);
				Viewport->setClearEveryFrame(true);
				Viewport->setBackgroundColour(Ogre::ColourValue(0, 0, 0, 0));
				Viewport->setOverlaysEnabled(false);
			}
			else
				Viewport->clear();

			// TODO: This does not result in Ogre giving the correct actual dimensions since it truncates instead of rounds.
			Viewport->setDimensions(0, 0, double(X(imageResolution))/RenderTarget->getWidth(), double(Y(imageResolution))/RenderTarget->getHeight());
			//Viewport->setDimensions(0, 0, 1.0, 1.0);
		}
	};

	constexpr Ogre::Real NearClipDistance = 1.0/1024;
}

struct UiLayer::ViewInfo
{
	const Root *Root;
	const View *View;
	Ogre::Camera *Camera;
	vec<size_t, 2> Resolution;
	object_pool<ViewImageInfo, 2> Images;

	explicit ViewInfo(const class Root *root, const class View *view, Video::PixelImageEncoding imageEncoding, Ogre::Camera *camera) :
		Root(root),
		View(view),
		Camera(camera),
		Images
		(
			[view, imageEncoding, camera]() { return new ViewImageInfo(view, imageEncoding, camera); }
		)
	{
	}

	~ViewInfo()
	{
		Camera->getSceneManager()->destroyCamera(Camera);
	}

	LayerViewImage Render()
	{
		const auto fov = View->GetFov();

		Resolution = View->GetRecommendedImageResolution();

		if (fov.GetAspectRatio() > X(Resolution)/Y(Resolution))
			Y(Resolution) = X(Resolution)/fov.GetAspectRatio();
		else
			X(Resolution) = Y(Resolution)*fov.GetAspectRatio();

		auto imageInfoPtr = Images.allocate();
		auto &imageInfo = *imageInfoPtr;

		imageInfo.Update(Resolution);

		const auto viewer = View->GetViewer();
		Ogre::Camera *camera = imageInfo.Camera;
		Ogre::Viewport *viewport = imageInfo.Viewport;
		
		camera->setFrustumExtents
		(
			NearClipDistance * tan(fov.Left),
			NearClipDistance * tan(fov.Right),
			NearClipDistance * tan(fov.Top),
			NearClipDistance * tan(fov.Bottom)
		);

		camera->setAspectRatio(View->GetAspectRatio());

		if (const auto viewPoseOpt = View->GetSpace().GetRelationPose(Root->GetSpace()))
		{
			const auto viewPose = *viewPoseOpt;

			// TODO: The choice to use the Viewer pose relative to its parent is questionable.
			//camera->setPosition(ToOgre(pose.Position));
			//camera->setOrientation(ToOgre(pose.Orientation));
			camera->setCustomViewMatrix(true, ToOgreAffine(viewPose).inverse());

			viewport->update();
		}
		else
			viewport->clear();

		/*
		auto texBuf = imageInfo.Texture->getBuffer();
		texBuf->lock(Ogre::HardwareBuffer::HBL_DISCARD);
		const auto &pixelBox = texBuf->getCurrentLock();

		uint8_t *data = static_cast<uint8_t*>(pixelBox.data);
		size_t delta = Ogre::PixelUtil::getNumElemBytes(imageInfo.Texture->getFormat());

		for (int y = 0; y < Y(Resolution); ++y)
		{
			for (int x = 0; x < X(Resolution); ++x)
			{
				auto colour = Ogre::ColourValue(double(x)/X(Resolution), double(y)/Y(Resolution), 0.0, 1.0);

				if ((x <= 1) or (y <= 1) or (X(Resolution) - 2 <= x) or (Y(Resolution) - 2 <= y))
					colour = Ogre::ColourValue::Blue;

				Ogre::PixelUtil::packColour(colour, imageInfo.Texture->getFormat(), data);
				data += delta;
			}

			for (int x = X(Resolution); x < imageInfo.Texture->getWidth(); ++x)
			{
				Ogre::PixelUtil::packColour(Ogre::ColourValue::White, imageInfo.Texture->getFormat(), data);
				data += delta;
			}

			data += pixelBox.getRowSkip() * delta;
		}

		for (int y = Y(Resolution); y < imageInfo.Texture->getHeight(); ++y)
		{
			for (int x = 0; x < imageInfo.Texture->getWidth(); ++x)
			{
				Ogre::PixelUtil::packColour(Ogre::ColourValue::White, imageInfo.Texture->getFormat(), data);
				data += delta;
			}

			data += pixelBox.getRowSkip() * delta;
		}

		texBuf->unlock();
		*/

		return LayerViewImage(fov, Resolution, managed_unique_ptr<Ogre::GL3PlusTexture>(move(imageInfoPtr), imageInfo.Texture.get()));
	}
};

UiLayer::UiLayer(Root *root, Video::PixelImageEncoding imageEncoding) :
	mRoot(root),
	mImageEncoding(imageEncoding)
{
	mRootLayerPreviewAddedConnection =
		mRoot->mLayerPreviewAdded.connect
		(
			[this](auto layerPreview)
			{
				for (const auto &viewer : mViewers)
					mLayerPreviewViewerRegistrations.emplace(pair(layerPreview, viewer), layerPreview->RegisterViewer(viewer));
			}
		);

	mRootLayerPreviewRemovedConnection =
		mRoot->mLayerPreviewRemoved.connect
		(
			[this](auto layerPreview)
			{
				for (const auto &viewer : mViewers)
					mLayerPreviewViewerRegistrations.erase(pair(layerPreview, viewer));
			}
		);
}

UiLayer::~UiLayer()
{
}

void UiLayer::HandleViewerAdded(Viewer *viewer)
{
	mViewers.insert(viewer);

	for (const auto layerPreview : mRoot->mLayerPreviews)
		mLayerPreviewViewerRegistrations.emplace(pair(layerPreview, viewer), layerPreview->RegisterViewer(viewer));
}

void UiLayer::HandleViewerRemoved(Viewer *viewer)
{
	mViewers.erase(viewer);

	for (const auto layerPreview : mRoot->mLayerPreviews)
		mLayerPreviewViewerRegistrations.erase(pair(layerPreview, viewer));
}

void UiLayer::HandleViewAdded(const View *view)
{
	auto viewer = view->GetViewer();

	Ogre::Camera *camera = viewer->mCameraNode->getCreator()->createCamera("Kros_XrUi_"s + to_string(uintptr_t(this)) + "_" + to_string(uintptr_t(view)));
	camera->setProjectionType(Ogre::ProjectionType::PT_PERSPECTIVE);
	camera->setNearClipDistance(NearClipDistance);
	viewer->mCameraNode->attachObject(camera);

	mViewInfos.emplace(view, make_unique<ViewInfo>(mRoot, view, mImageEncoding, camera));
}

void UiLayer::HandleViewRemoved(const View *view)
{
	mViewInfos.erase(view);
}

LayerFrame UiLayer::Render(const Viewer *viewer)
{
	LayerFrame frame(viewer->GetSpace());

	for (const auto &layerPreview : mRoot->mLayerPreviews)
		layerPreview->Prerender(viewer);

	for (const auto view : viewer->GetViews())
		frame.SetViewImage(view, Render(view));

	for (const auto &layerPreview : mRoot->mLayerPreviews)
		layerPreview->Prerender(nullptr);

	return frame;
}

LayerViewImage UiLayer::Render(const View *view)
{
	for (const auto &layerPreview : mRoot->mLayerPreviews)
		layerPreview->Prerender(view);

	return mViewInfos.at(view)->Render();
}
