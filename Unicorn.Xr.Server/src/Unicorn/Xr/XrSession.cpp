#include "XrSession.hpp"

#include <algorithm>
#include <boost/qvm/quat_access.hpp>

#include <OgreCamera.h>
#include <OgreConfigFile.h>
#include <OgreEntity.h>
#include <OgreFontManager.h>
#include <OgreRenderWindow.h>
#include <OgreRoot.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTextureManager.h>
#include <OgreViewport.h>

#include <OISInputManager.h>

#include "Root.hpp"
#include "Reference/HumanScale.hpp"
#include "Tests/Playground.hpp"
#include "Viewers/SimulatorViewer.hpp"
#include "Viewers/OpenvrSimulatorViewer.hpp"

#include "Tests/Containers/FreeformTest.hpp"
#include "Tests/Containers/LinearTest.hpp"

using namespace std;
using namespace boost::qvm;
using namespace OIS;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Viewers;

template <typename T>
constexpr const T &clamp(const T &val, const T &low, const T &high)
{
	return max(low, min(val, high));
}

XrSession::XrSession() :
	mShutdown(false)
{
	SetupOgreAndOis();
	SetupXr();
}

XrSession::~XrSession()
{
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

	if (!mOgreRoot->restoreConfig())
	{
		if (!mOgreRoot->showConfigDialog())
			return false;
	}

	mWindow = mOgreRoot->initialise(true, "Unicorn XR Server Simulator");
	//mOgreRoot->initialise(false);
	//mWindow = mOgreRoot->getRenderSystem()->_createRenderWindow("Unicorn XR Server Simulator", 800, 600, false);

	mSceneManager = mOgreRoot->createSceneManager(Ogre::ST_GENERIC);

	Ogre::TextureManager::getSingleton().setDefaultNumMipmaps(5);
	Ogre::ResourceGroupManager::getSingleton().initialiseAllResourceGroups();
	mFontManager = make_unique<Ogre::FontManager>();

	size_t windowHnd;
	mWindow->getCustomAttribute("WINDOW", &windowHnd);
	mInputManager = OIS::InputManager::createInputSystem(windowHnd);

	mOgreRoot->addFrameListener(this);

	return true;
}

bool XrSession::SetupXr()
{
	mXrViewer = yield_shared(new Xr::Viewers::SimulatorViewer(mWindow, mInputManager));
	//mXrViewer = yield_shared(new Xr::Viewers::OpenvrSimulatorViewer(mWindow));
	mXrViewer->SetPosition(0, Xr::Reference::Human::Height::cFemale5p, 0);
	//mXrViewer->LookAt({{0, 0, -256}});

	mSceneManager->setAmbientLight(Ogre::ColourValue(0.75, 0.75, 0.75));

	Ogre::SceneNode *lightNode = mSceneManager->getRootSceneNode()->createChildSceneNode();
	Ogre::Light* light = mSceneManager->createLight("MainLight");
	light->setType(Ogre::Light::LightTypes::LT_POINT);
	lightNode->attachObject(light);
	lightNode->setPosition(0, 0, 0);

	/*Ogre::Entity* ogreEntity = mSceneManager->createEntity("ogrehead.mesh");
	Ogre::SceneNode* ogreNode = mSceneManager->getRootSceneNode()->createChildSceneNode();
	ogreNode->setPosition(0, -64, -64);
	ogreNode->attachObject(ogreEntity);*/

	Ogre::SceneNode* xrRootNode = mSceneManager->getRootSceneNode()->createChildSceneNode();
	xrRootNode->setPosition(0, 0, 0);
	mXrRoot = yield_shared(new Xr::Root(this, xrRootNode));
	mXrRoot->AddChild(mXrViewer);

	//auto playground = yield_shared(new Xr::Tests::Playground(mXrViewer));
	auto playground = yield_shared(new Xr::Tests::Containers::FreeformTest());
	playground->SetPosition(0, Xr::Reference::Human::Height::cFemale5p, 0);
	mXrRoot->AddChild(playground);

	return true;
}

bool XrSession::Run()
{
	while (true)
	{
		Ogre::WindowEventUtilities::messagePump();

		if (!mOgreRoot->_fireFrameStarted())
			return false;

		if (!mOgreRoot->_fireFrameRenderingQueued())
			return false;

		mXrViewer->Update();

		if (!mOgreRoot->_fireFrameEnded())
			return false;
	}

	//mOgreRoot->startRendering();

	return true;
}

void XrSession::Stop()
{
	mShutdown = true;
}

bool XrSession::frameStarted(const Ogre::FrameEvent& evt)
{
	return true;
}

bool XrSession::frameRenderingQueued(const Ogre::FrameEvent& evt)
{
	return !mShutdown;
}
