#include "OpenvrSimulatorViewer.hpp"

#include <OgreCamera.h>
#include <OgreRenderWindow.h>
#include <OgreRoot.h>
#include <OgreSceneNode.h>
#include <OgreViewport.h>
#include <OgreTextureManager.h>
#include <OgreRenderTexture.h>
#include <OgreGLTextureCommon.h>

#include <openvr.h>

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Viewers;

static void InitializeTexture(vr::Texture_t *openvrTexture, Ogre::Camera &camera, uint32_t width, uint32_t height)
{
	Ogre::TexturePtr ogreTexture =
		Ogre::TextureManager::getSingleton()
			.createManual
			(
				"OpenvrEye" + to_string(uint64_t(openvrTexture)),
				Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
				Ogre::TEX_TYPE_2D,
				width, height, 0,
				Ogre::PF_R8G8B8,
				Ogre::TU_RENDERTARGET
			);

	if (auto *ogreGlTexture = dynamic_cast<Ogre::GLTextureCommon*>(ogreTexture.get()))
	{
		auto id = ogreGlTexture->getGLID();

		openvrTexture->handle = reinterpret_cast<void*>(id);
		openvrTexture->eType = vr::TextureType_OpenGL;
		openvrTexture->eColorSpace = vr::ColorSpace_Auto;
	}

	Ogre::RenderTexture *renderTexture = ogreTexture->getBuffer()->getRenderTarget();
	Ogre::Viewport *viewport = renderTexture->addViewport(&camera);
	viewport->setClearEveryFrame(true);
	viewport->setBackgroundColour(Ogre::ColourValue::Black);
	viewport->setOverlaysEnabled(false);
}

OpenvrSimulatorViewer::OpenvrSimulatorViewer(Ogre::RenderWindow *monoWindow) :
	mOpenvrTextureLeft(new vr::Texture_t()),
	mOpenvrTextureRight(new vr::Texture_t()),
	mWindowMono(monoWindow),
	mCameraMono(nullptr),
	mCameraLeft(nullptr),
	mCameraRight(nullptr)
{
	vr::HmdError openvrError;
	mOpenvr = vr::VR_Init(&openvrError, vr::VRApplication_Scene);

	uint32_t width, height;
	mOpenvr->GetRecommendedRenderTargetSize(&width, &height);

	InitializeTexture(mOpenvrTextureLeft.get(), *mCameraLeft, width, height);
	InitializeTexture(mOpenvrTextureRight.get(), *mCameraRight, width, height);
}

OpenvrSimulatorViewer::~OpenvrSimulatorViewer()
{
	vr::VR_Shutdown();
	mOpenvr = nullptr;
}

void OpenvrSimulatorViewer::HandleSceneChanged()
{
	auto sceneNode = GetSceneNode();

	mCameraMono = sceneNode->getCreator()->createCamera("Camera");
	mCameraMono->setNearClipDistance(0.001);

	auto cameraNode = sceneNode->createChildSceneNode();
	cameraNode->lookAt(Ogre::Vector3(0, 0, -256), Ogre::Node::TransformSpace::TS_PARENT);
	cameraNode->attachObject(mCameraMono);

	mWindowMono->removeAllViewports();
	/*
	mViewportMono = unique_ptr<Ogre::Viewport>(mWindowMono->addViewport(mCameraMono));
	mViewportMono->setBackgroundColour(Ogre::ColourValue(0, 0, 0));

	mCameraMono->setAspectRatio
	(
		Ogre::Real(mViewportMono->getActualWidth()) / Ogre::Real(mViewportMono->getActualHeight())
	);
	*/
}
