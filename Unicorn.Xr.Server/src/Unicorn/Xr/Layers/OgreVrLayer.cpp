#include "OgreVrLayer.hpp"

#include <OgreCamera.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTextureManager.h>
#include <OgreViewport.h>

#include <Unicorn/Utils/Memory/object_pool.hpp>

#include "Unicorn/Xr/detail/OgreConvert.hpp"
#include "Unicorn/Xr/detail/OgreMediaConvert.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Layers;

namespace
{
	class ViewImageInfo
	{
		public:
			ViewImageInfo(const View *view, Video::PixelImageEncoding imageEncoding, Ogre::Camera *camera);
			~ViewImageInfo();

			Ogre::GL3PlusTexture *GetTexture();
			Ogre::Viewport *GetViewport();
		private:
			const View *mView;
			Video::PixelImageEncoding mImageEncoding;
			Ogre::Camera *mCamera;
			shared_ptr<Ogre::GL3PlusTexture> mTexture;
			Ogre::RenderTarget *mRenderTarget;
			Ogre::Viewport *mViewport;
	};

	ViewImageInfo::ViewImageInfo(const View *view, Video::PixelImageEncoding imageEncoding, Ogre::Camera *camera) :
		mView(view),
		mImageEncoding(imageEncoding),
		mCamera(camera),
		mRenderTarget(nullptr),
		mViewport(nullptr)
	{
	}

	ViewImageInfo::~ViewImageInfo()
	{
		if (mTexture)
		{
			Ogre::TextureManager::getSingleton().remove(mTexture);
			mTexture = nullptr;
		}
	}

	Ogre::GL3PlusTexture *ViewImageInfo::GetTexture()
	{
		vec<size_t, 2> textureResolution = { 1920, 1080 };

		if (mTexture)
			textureResolution = { mTexture->getWidth(), mTexture->getHeight() };

		const auto imageResolution = mView->GetRecommendedImageResolution();
		X(textureResolution) = max(X(textureResolution), X(imageResolution));
		Y(textureResolution) = max(Y(textureResolution), Y(imageResolution));

		const auto depth = mView->GetImageArraySize();
		const auto mipmapCount = mView->GetImageMipmapCount();

		if (!mTexture or mTexture->getWidth() < X(textureResolution) or mTexture->getHeight() < Y(textureResolution))
		{
			if (mTexture)
			{
				Ogre::TextureManager::getSingleton().remove(mTexture);
				mTexture = nullptr;
			}

			mTexture =
				checked_dynamic_pointer_cast<Ogre::GL3PlusTexture>
				(
					Ogre::TextureManager::getSingleton()
						.createManual
						(
							"Texture_" + to_string(uintptr_t(this)) + "_" + to_string(0),
							Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
							Ogre::TEX_TYPE_2D,
							X(textureResolution), Y(textureResolution), depth, mipmapCount,
							ToOgre(mImageEncoding),
							Ogre::TU_RENDERTARGET
						)
				);

			mRenderTarget = mTexture->getBuffer()->getRenderTarget();
			mRenderTarget->setAutoUpdated(false);
			mRenderTarget->removeAllViewports();

			if (mViewport)
				delete mViewport;

			mViewport = mRenderTarget->addViewport(mCamera);
			mViewport->setClearEveryFrame(true);
			mViewport->setBackgroundColour(Ogre::ColourValue(0, 0, 0, 0));
			mViewport->setOverlaysEnabled(false);
		}
		else
			mViewport->clear();

		// TODO: This does not result in Ogre giving the correct actual dimensions since it truncates instead of rounds.
		mViewport->setDimensions(0, 0, double(X(imageResolution))/mRenderTarget->getWidth(), double(Y(imageResolution))/mRenderTarget->getHeight());

		return mTexture.get();
	}

	Ogre::Viewport *ViewImageInfo::GetViewport()
	{
		return mViewport;
	}
}

class OgreVrLayer::ViewInfo
{
	public:
		ViewInfo(Space space, Ogre::SceneNode *ogreNode, const View *view, Video::PixelImageEncoding imageEncoding, double nearClipDistance);
		ViewInfo(ViewInfo &&other);

		void SetNearClipDistance(double nearClipDistance);

		LayerViewImage Render();
	private:
		Space mSpace;
		const View *mView;
		Ogre::Camera *mCamera;
		double mNearClipDistance;

		object_pool<ViewImageInfo, 2> mImages;
};

OgreVrLayer::ViewInfo::ViewInfo(Space space, Ogre::SceneNode *ogreNode, const View *view, Video::PixelImageEncoding imageEncoding, double nearClipDistance) :
	mSpace(move(space)),
	mView(view),
	mCamera(ogreNode->getCreator()->createCamera("Unicorn_Xr_" + to_string(uintptr_t(view)))),
	mNearClipDistance(nearClipDistance),
	mImages
	(
		[this, view, imageEncoding]() { return new ViewImageInfo(view, imageEncoding, mCamera); }
	)
{
	mCamera->setProjectionType(Ogre::ProjectionType::PT_PERSPECTIVE);
	ogreNode->attachObject(mCamera);

	SetNearClipDistance(mNearClipDistance);
}

OgreVrLayer::ViewInfo::ViewInfo(ViewInfo &&other) :
	mSpace(move(other.mSpace)),
	mView(exchange(other.mView, nullptr)),
	mCamera(exchange(other.mCamera, nullptr)),
	mNearClipDistance(exchange(other.mNearClipDistance, 0)),
	mImages(move(other.mImages))
{
}

void OgreVrLayer::ViewInfo::SetNearClipDistance(double nearClipDistance)
{
	mNearClipDistance = nearClipDistance;
	mCamera->setNearClipDistance(mNearClipDistance);
}

LayerViewImage OgreVrLayer::ViewInfo::Render()
{
	const auto fov = mView->GetFov();
	auto resolution = mView->GetRecommendedImageResolution();

	if (fov.GetAspectRatio() > X(resolution)/Y(resolution))
		Y(resolution) = X(resolution)/fov.GetAspectRatio();
	else
		X(resolution) = Y(resolution)*fov.GetAspectRatio();

	auto imageInfoPtr = mImages.allocate();
	auto &imageInfo = *imageInfoPtr;
	auto texture = managed_unique_ptr<Ogre::GL3PlusTexture>(move(imageInfoPtr), imageInfo.GetTexture());

	const auto viewer = mView->GetViewer();
	Ogre::Viewport *viewport = imageInfo.GetViewport();
	
	mCamera->setFrustumExtents
	(
		mNearClipDistance * tan(fov.Left),
		mNearClipDistance * tan(fov.Right),
		mNearClipDistance * tan(fov.Top),
		mNearClipDistance * tan(fov.Bottom)
	);

	mCamera->setAspectRatio(mView->GetAspectRatio());

	if (const auto viewPoseOpt = mView->GetSpace().GetRelationPose(mSpace))
	{
		const auto viewPose = *viewPoseOpt;

		mCamera->setCustomViewMatrix(true, ToOgreAffine(viewer->GetPose().OffsetBy(viewPose)).inverse());
		viewport->update();
	}
	else
		viewport->clear();

	return LayerViewImage(fov, resolution, move(texture));
}

OgreVrLayer::OgreVrLayer(SpaceSpec specifiedSpace, Ogre::SceneManager *scene, Video::PixelImageEncoding imageEncoding) :
	mSpaceSpecified(move(specifiedSpace)),
	mScene(scene),
	mImageEncoding(imageEncoding),
	mNearClipDistance(1.0/1024 * si::meters)
{
}

void OgreVrLayer::HandleViewAdded(const View *view)
{
	mViewInfos.emplace
	(
		piecewise_construct,
		forward_as_tuple(view),
		forward_as_tuple
		(
			mSpaceSpecified.Compute(view->GetViewer()),
			mScene->getRootSceneNode(), view, mImageEncoding, mNearClipDistance / si::meters
		)
	);
}

void OgreVrLayer::HandleViewRemoved(const View *view)
{
	mViewInfos.erase(view);
}
