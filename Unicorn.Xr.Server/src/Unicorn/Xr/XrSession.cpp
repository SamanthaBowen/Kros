#include "XrSession.hpp"

#include <algorithm>

#include <boost/qvm/map_mat_mat.hpp>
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
#include "detail/BoostQvmToOgre.hpp"
#include "detail/ClipNode.hpp"
#include "Reference/HumanScale.hpp"
#include "Tests/Playground.hpp"
#include "Viewers/SimulatorViewer.hpp"
#include "Viewers/OpenvrSimulatorViewer.hpp"

//#include "Tests/Containers/FreeformTest.hpp"
//#include "Tests/Containers/LinearTest.hpp"

using namespace std;
using namespace boost::qvm;
using namespace OIS;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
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
	mSceneManager->addRenderObjectListener(this);

	return true;
}

bool XrSession::SetupXr()
{
	mXrViewer = yield_shared(new Xr::Viewers::SimulatorViewer(mWindow, mInputManager));
	mXrViewer->SetPosition(0, Xr::Reference::Human::Height::cFemale5p, 0);
	//mXrViewer = yield_shared(new Xr::Viewers::OpenvrSimulatorViewer(mWindow));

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

	auto playground = yield_shared(new Xr::Tests::Playground(mXrViewer));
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

namespace
{
	bool GetAreNormalsOpposite(const vec<double, 3> &v0, const vec<double, 3> &v1)
	{
		return
			((Z(v0) <= 0) and (Z(v1) > 0)) or
			((Z(v0) > 0) and (Z(v1) <= 0));
	}

	void ProcessEdge(const array<vec<double, 3>, 6> &faceNormals, size_t face0, size_t face1)
	{
		if (GetAreNormalsOpposite(faceNormals[face0], faceNormals[face1]))
		{
			cout << " ";

			switch (face0 / 2)
			{
				case 0:
					cout << "x";
					break;
				case 1:
					cout << "y";
					break;
				case 2:
					cout << "z";
					break;
				default:
					cout << "?";
					break;
			}

			if ((face0 % 2) == 0)
				cout << "-";
			else
				cout << "+";

			switch (face1 / 2)
			{
				case 0:
					cout << "x";
					break;
				case 1:
					cout << "y";
					break;
				case 2:
					cout << "z";
					break;
				default:
					cout << "?";
					break;
			}

			if ((face1 % 2) == 0)
				cout << "-";
			else
				cout << "+";
		}
	}
}

void XrSession::notifyRenderSingleObject
(
	Ogre::Renderable *renderable,
	const Ogre::Pass *pass,
	const Ogre::AutoParamDataSource *source,
	const Ogre::LightList *lightList,
	bool suppressRenderStateChanges
)
{
	static int gFrameCount = 0;

	auto clipNodeAny = renderable->getUserObjectBindings().getUserAny("Unicorn_ClipNode");

	if (clipNodeAny.has_value())
	{
		while (gFrameCount >= 16*60)
			gFrameCount -= 16*60;

		if (gFrameCount == 0)
		{
			const auto vp = ToBoostQvm(source->getViewProjectionMatrix());

			const ClipNode *clipNode = Ogre::any_cast<const ClipNode *>(clipNodeAny);

			for (auto cn = clipNode; cn != nullptr; cn = cn->GetParent())
			{
				const auto &box = cn->GetBox();
				auto corners = box.GetCorners();

				for (auto &corner : corners)
					corner = XYZ(vp * XYZ1(corner));

				array<vec<double, 3>, 6> faceNormals;
				faceNormals[0] = normalized(cross(corners[1] - corners[0], corners[2] - corners[0])); // Face X-
				faceNormals[1] = normalized(cross(corners[4+2] - corners[4], corners[4+1] - corners[4])); // Face X+
				faceNormals[2] = normalized(cross(corners[4] - corners[0], corners[1] - corners[0])); // Face Y-
				faceNormals[3] = normalized(cross(corners[2+1] - corners[2], corners[2+4] - corners[2])); // Face Y+
				faceNormals[4] = normalized(cross(corners[2] - corners[0], corners[4] - corners[0])); // Face Z-
				faceNormals[5] = normalized(cross(corners[1+4] - corners[1], corners[1+2] - corners[1])); // Face Z+

				cout << "Edges:";

				ProcessEdge(faceNormals, 0, 2); // Edge X- Y-
				ProcessEdge(faceNormals, 0, 3); // Edge X- Y+
				ProcessEdge(faceNormals, 0, 4); // Edge X- Z-
				ProcessEdge(faceNormals, 0, 5); // Edge X- Z+
				ProcessEdge(faceNormals, 1, 2); // Edge X+ Y-
				ProcessEdge(faceNormals, 1, 3); // Edge X+ Y+
				ProcessEdge(faceNormals, 1, 4); // Edge X+ Z-
				ProcessEdge(faceNormals, 1, 5); // Edge X+ Z+
				ProcessEdge(faceNormals, 2, 4); // Edge Y- Z-
				ProcessEdge(faceNormals, 2, 5); // Edge Y- Z+
				ProcessEdge(faceNormals, 3, 4); // Edge Y+ Z-
				ProcessEdge(faceNormals, 3, 5); // Edge Y+ Z+

				cout << endl;

				// TODO: Apply transforms or whatever.
			}
		}

		++gFrameCount;
	}
}
