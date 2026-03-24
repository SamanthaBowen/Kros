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

#include "UiLayer.hpp"

#include <algorithm>
#include <Kros/Utils/Casts.hpp>
#include <Kros/Utils/Memory/object_pool.hpp>

#include <OgreCamera.h>
#include <OgreRenderTarget.h>
#include <OgreSceneManager.h>
#include <OgreViewport.h>

#include "Kros/XrUi/Scenes/RenderTargetHandle.hpp"
#include "Kros/XrUi/Scenes/Images/ImageHandle.hpp"
#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"
#include "Kros/XrUi/Widgets/LayerPreview.hpp"

#include "../detail/OgreConvert.hpp"
#include "../detail/OgreMediaConvert.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;
using namespace Kros::Aux::Media;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Layers;
using namespace Kros::XrUi::Scenes;

namespace
{
	struct ViewImageInfo
	{
		const View *View;
		Ogre::Camera *Camera;
		Video::PixelImageEncoding ImageEncoding;
		vec<size_t, 2> TextureResolution;
		DynamicImageHandle Texture;
		RenderTargetHandle RenderTarget;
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

			const ImageFormat format
			{
				ImageEncoding,
				ImageShape
				{
					ImageType::_2d,
					XY1(View->GetRecommendedImageResolution()),
					View->GetImageArraySize()
				},
				View->GetImageMipmapCount()
			};

			if (!Texture or (Texture.GetFormat() != format))
			{
				Texture = Renderer::GetInstance()->MakeDynamicImage(format, true, true);
				RenderTarget = Renderer::GetInstance()->MakeRenderTarget(Texture);

				// Ogre seems to delete viewports for us.
				//if (Viewport)
				//	delete Viewport;

				Viewport = RenderTarget.GetOgre()->addViewport(Camera);
				Viewport->setClearEveryFrame(true);
				Viewport->setBackgroundColour(Ogre::ColourValue(0, 0, 0, 0));
				Viewport->setOverlaysEnabled(false);
			}
			else
				Viewport->clear();

			const auto textureResolution = Texture.GetFormat().Shape.Resolution;

			// TODO: This does not result in Ogre giving the correct actual dimensions since it truncates instead of rounds.
			Viewport->setDimensions(0, 0, double(X(imageResolution))/X(textureResolution), double(Y(imageResolution))/Y(textureResolution));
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

		return LayerViewImage(fov, Resolution, imageInfo.Texture);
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
	const auto rootSceneNode = mRoot->GetSceneNode();

	Ogre::Camera *camera = rootSceneNode->getCreator()->createCamera("Kros_XrUi_"s + to_string(uintptr_t(this)) + "_" + to_string(uintptr_t(view)));
	camera->setProjectionType(Ogre::ProjectionType::PT_PERSPECTIVE);
	camera->setNearClipDistance(NearClipDistance);

	rootSceneNode->attachObject(camera);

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
