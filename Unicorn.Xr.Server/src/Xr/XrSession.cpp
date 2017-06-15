#include <algorithm>
#include <boost/qvm/quat_access.hpp>

#include <OgreConfigFile.h>
#include <OgreRoot.h>
#include <OgreRenderWindow.h>
#include <OgreSceneManager.h>
#include <OgreOverlaySystem.h>
#include <OgreCamera.h>
#include <OgreViewport.h>

#include "XrSession.hpp"
#include <SdkCameraMan.h>

#include "Root.hpp"
#include "Cursor.hpp"
#include "Tests/Playground.hpp"

#include "Gestures/Pointing.hpp"
#include "Gestures/Touch.hpp"
#include "Gestures/Grab.hpp"

#include "Reference/HumanScale.hpp"

#include "../MovableText.h"

using namespace std;
using namespace boost::qvm;
using namespace OIS;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

template <typename T>
constexpr const T &clamp(const T &val, const T &low, const T &high)
{
	return max(low, min(val, high));
}

XrSession::XrSession() :
	mXrMouseMode(MouseMode::Cursor),
	mXrMouseZ(Reference::Human::ThumbTipReach::cFemale5p),
	mShutdown(false)
{
	SetupOgreAndOis();
	SetupXr();
}

XrSession::~XrSession()
{
	mTrayManager.reset();
	mCameraMan.reset();
	mOverlaySystem.reset();

	Ogre::WindowEventUtilities::removeWindowEventListener(mWindow, this);
	windowClosed(mWindow);
}

bool XrSession::SetupOgreAndOis()
{
	mConfigResources = "resources.cfg";
	mConfigPlugins = "plugins.cfg";

	mOgreRoot = make_unique<Ogre::Root>(mConfigPlugins);

	Ogre::ConfigFile cf;
	cf.load(mConfigResources);

	for (auto &&section : cf.getSettingsBySection())
	{
		auto sectionName = section.first;
		const Ogre::ConfigFile::SettingsMultiMap &settings = section.second;

		for (auto &&setting : settings)
		{
			auto locType = setting.first;
			auto name = setting.second;

			Ogre::ResourceGroupManager::getSingleton().addResourceLocation(name, locType, sectionName);
		}
	}

	if (!mOgreRoot->showConfigDialog())
		return false;

	mWindow = mOgreRoot->initialise(true, "Unicorn XR Server Simulator");

	mSceneManager = mOgreRoot->createSceneManager(Ogre::ST_GENERIC);
	mOverlaySystem = make_unique<Ogre::OverlaySystem>();
	mSceneManager->addRenderQueueListener(mOverlaySystem.get());

	mCamera = mSceneManager->createCamera("Camera");
	mCamera->setPosition(Ogre::Vector3(0,0,0));
	mCamera->lookAt(Ogre::Vector3(0,0,-300));
	mCamera->setNearClipDistance(0.001);

	mCameraMan = make_unique<OgreBites::SdkCameraMan>(mCamera);
	mCameraMan->setTopSpeed(2);

	Ogre::Viewport *vp = mWindow->addViewport(mCamera);
	vp->setBackgroundColour(Ogre::ColourValue(0, 0, 0));

	mCamera->setAspectRatio
	(
		Ogre::Real(vp->getActualWidth()) / Ogre::Real(vp->getActualHeight())
	);

	Ogre::TextureManager::getSingleton().setDefaultNumMipmaps(5);
	Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();

	size_t windowHnd;
	mWindow->getCustomAttribute("WINDOW", &windowHnd);
	mInputManager = OIS::InputManager::createInputSystem(windowHnd);

	mKeyboard = static_cast<OIS::Keyboard*>(mInputManager->createInputObject(OIS::OISKeyboard, true));
	mKeyboard->setGrab(false);
	mKeyboard->capture();
	mMouse = static_cast<OIS::Mouse*>(mInputManager->createInputObject(OIS::OISMouse, true));
	mMouse->setGrab(false);
	mMouse->setHide(false);
	mMouse->capture();
	mKeyboard->setEventCallback(this);
	mMouse->setEventCallback(this);
	windowResized(mWindow);
	Ogre::WindowEventUtilities::addWindowEventListener(mWindow, this);

	mInputContext.mKeyboard = mKeyboard;
	mInputContext.mMouse = mMouse;
	mTrayManager = make_unique<OgreBites::SdkTrayManager>("InterfaceName", mWindow, mInputContext, (OgreBites::SdkTrayListener*)this);
	mTrayManager->showFrameStats(OgreBites::TL_BOTTOMLEFT);
	mTrayManager->showLogo(OgreBites::TL_BOTTOMRIGHT);
	mTrayManager->hideCursor();

	mOgreRoot->addFrameListener(this);

	return true;
}

bool XrSession::SetupXr()
{
	mSceneManager->setAmbientLight(Ogre::ColourValue(0.75, 0.75, 0.75));
	Ogre::Light* light = mSceneManager->createLight("MainLight");
	light->setType(Ogre::Light::LightTypes::LT_POINT);
	light->setPosition(0, 0, 0);

	Ogre::Entity* ogreEntity = mSceneManager->createEntity("ogrehead.mesh");
	Ogre::SceneNode* ogreNode = mSceneManager->getRootSceneNode()->createChildSceneNode();
	ogreNode->setPosition(0, -64, -64);
	ogreNode->attachObject(ogreEntity);

	Ogre::MovableText* text =
		new Ogre::MovableText
		(
			"UnicornXrTextTest",
			"Move yourself around the world by holding down Shift and using WASD.\n"
			"The colored cube attached to your cursor is a 3D cursor that can simulate VR gestures.\n"
			"Use the scroll wheel to move the 3D cursor towards/away from you.\n"
			"Hold the mouse's left button to grab and drag the big or small boxes around.",
			"BlueHighway-96"
		);

	text->setTextAlignment(Ogre::MovableText::HorizontalAlignment::H_CENTER, Ogre::MovableText::VerticalAlignment::V_CENTER);
	text->setCharacterHeight(0.1);
	Ogre::SceneNode* textNode = mSceneManager->getRootSceneNode()->createChildSceneNode();
	textNode->setPosition(0, 1, -2);
	textNode->attachObject(text);

	Ogre::SceneNode* xrRootNode = mSceneManager->getRootSceneNode()->createChildSceneNode();
	xrRootNode->setPosition(0, 0, 0);
	mXrRoot = yield_shared(new Xr::Root(xrRootNode));
	mXrRoot->AddChild(mXrCursor = yield_shared(new Xr::Cursor()));
	mXrRoot->AddChild(yield_shared(new Xr::Tests::Playground()));

	mXrGesturePointing = make_shared<Gestures::AbsolutePointing>(Geometry::Ray({{0, 0, 0}}, {{1, 0, 0}}));
	mXrRoot->InjectGesture(mXrGesturePointing);

	mXrGestureTouch = make_shared<Gestures::AbsoluteTouch>(Geometry::Sphere({{0, 0, 0}}, 0.01));
	mXrRoot->InjectGesture(mXrGestureTouch);

	//mXrCursor->mSceneNode->attachObject(light);

	return true;
}

bool XrSession::Run()
{
	/*
	while (true)
	{
		Ogre::WindowEventUtilities::messagePump();

		if (!mOgreRoot->renderOneFrame())
			return false;
	}*/
	mOgreRoot->startRendering();
	return true;
}

void XrSession::SetMouseMode(MouseMode mouseMode)
{
	mXrMouseMode = mouseMode;

	switch (mouseMode)
	{
		case MouseMode::Freelook:
			mMouse->setGrab(true);
			mMouse->setHide(true);
			break;
		case MouseMode::Cursor:
			mMouse->setGrab(false);
			mMouse->setHide(false);
			break;
	}
}

void XrSession::windowResized(Ogre::RenderWindow* rw)
{
	unsigned int width, height, depth;
	int left, top;
	rw->getMetrics(width, height, depth, left, top);

	const OIS::MouseState &ms = mMouse->getMouseState();
	ms.width = width;
	ms.height = height;
}

void XrSession::windowClosed(Ogre::RenderWindow* rw)
{
	if (rw == mWindow)
	{
		if (mInputManager)
		{
			mInputManager->destroyInputObject(mMouse);
			mInputManager->destroyInputObject(mKeyboard);

			OIS::InputManager::destroyInputSystem(mInputManager);
			mInputManager = nullptr;
		}
	}
}

bool XrSession::frameStarted(const Ogre::FrameEvent& evt)
{
	static double oldX, oldY;

	mMouse->capture();

	Ogre::Ray oRay;

	if (mXrMouseMode == MouseMode::Freelook)
		oRay = mCamera->getCameraToViewportRay(oldX, oldY);
	else if (mXrMouseMode == MouseMode::Cursor)
	{
		auto &&mouseState = mMouse->getMouseState();
		auto mouseX = oldX = double(mouseState.X.abs) / mouseState.width;
		auto mouseY = oldY = double(mouseState.Y.abs) / mouseState.height;

		oRay = mCamera->getCameraToViewportRay(mouseX, mouseY);
	}

	Unicorn::Xr::Geometry::Ray ray;

	ray.Start = {{oRay.getOrigin().x, oRay.getOrigin().y, oRay.getOrigin().z}};
	ray.Direction = {{oRay.getDirection().x, oRay.getDirection().y, oRay.getDirection().z}};

	auto oOrientation = mCamera->getOrientation();
	quat<double> orientation;
	S(orientation) = oOrientation.w;
	X(orientation) = oOrientation.x;
	Y(orientation) = oOrientation.y;
	Z(orientation) = oOrientation.z;

	mXrCursor->SetPose(ray.Start + normalized(ray.Direction) * mXrMouseZ, orientation);
	ray.Start = mXrCursor->GetPosition();
	mXrGesturePointing->SetRay(ray);
	mXrGestureTouch->SetSphere(Sphere(mXrCursor->GetPosition(), 0.01));

	if (mXrGestureGrab)
		mXrGestureGrab->SetPose(mXrCursor->GetPose());

	// TODO: Hack, use events instead.
	mXrRoot->InjectGesture(mXrGesturePointing);
	mXrRoot->InjectGesture(mXrGestureTouch);

	if (mXrGestureGrab)
		mXrRoot->InjectGesture(mXrGestureGrab);

	return true;
}

bool XrSession::frameRenderingQueued(const Ogre::FrameEvent& evt)
{
	if (mShutdown || mWindow->isClosed())
		return false;

	mKeyboard->capture();
	mTrayManager->frameRenderingQueued(evt);

	if (!mTrayManager->isDialogVisible())
		mCameraMan->frameRenderingQueued(evt);

	return true;
}

bool XrSession::keyPressed(const KeyEvent &arg)
{
	if (arg.key == KC_ESCAPE)
		mShutdown = true;

	if (mXrMouseMode == MouseMode::Freelook)
		mCameraMan->injectKeyDown(arg);

	if (arg.key == KeyCode::KC_LSHIFT)
		SetMouseMode(MouseMode::Freelook);

	return true;
}

bool XrSession::keyReleased(const KeyEvent &arg)
{
	if (arg.key == KeyCode::KC_LSHIFT)
		SetMouseMode(MouseMode::Cursor);

	if (mXrMouseMode == MouseMode::Freelook || arg.key != KeyCode::KC_LSHIFT)
		mCameraMan->injectKeyUp(arg);

	return true;
}

bool XrSession::mouseMoved(const MouseEvent &arg)
{
	if (mTrayManager->injectMouseMove(arg))
		return true;

	auto &&mouseZ = arg.state.Z.rel;

	if (mouseZ != 0)
		mXrMouseZ = clamp(mXrMouseZ + mouseZ * 0.01/120, 0.0, Reference::Human::ThumbTipReach::cMale95p);

	if (mXrMouseMode == MouseMode::Freelook)
		mCameraMan->injectMouseMove(arg);

	return true;
}

bool XrSession::mousePressed(const MouseEvent &arg, OIS::MouseButtonID id)
{
	if (mTrayManager->injectMouseDown(arg, id))
		return true;

	if (id == OIS::MB_Left)
		mXrGestureGrab = make_shared<AbsoluteGrab>(Sphere(mXrCursor->GetPosition(), 0), mXrCursor->GetPose().Orientation);

	//mCameraMan->injectMouseDown(arg, id);
	return true;
}

bool XrSession::mouseReleased(const MouseEvent &arg, OIS::MouseButtonID id)
{
	if (mTrayManager->injectMouseUp(arg, id))
		return true;

	if (id == OIS::MB_Left)
	{
		mXrGestureGrab->Unmake();
		mXrGestureGrab = nullptr;
	}

	//mCameraMan->injectMouseUp(arg, id);
	return true;
}
