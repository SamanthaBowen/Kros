#include "World.hpp"

#include <OgreRoot.h>
#include <OgreMaterialManager.h>
#include <OgreMeshManager.h>
#include <OgreTechnique.h>

#include <Kros/Utils/Math/Constants.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>
#include <Kros/XrUi/Scenes/Materials/SolidColorMaterial.hpp>
#include <Kros/XrUi/Scenes/Materials/PhongMaterial.hpp>

#include "Kros/Sdk/Simulator/detail/MaterialConverter.hpp"

#include "PlayerSword.hpp"
#include "Robot.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils::Geometry;
using namespace Kros::Utils::Math;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;
using namespace Kros::Sdk::Simulator::detail;
using namespace Kros::Sdk::Simulator::Mockups::VrGame;

World::World() :
	mScene(Ogre::Root::getSingleton().createSceneManager()),
	mPhysicsConfiguration(make_unique<btDefaultCollisionConfiguration>()),
	mPhysicsDispatcher(make_unique<btCollisionDispatcher>(mPhysicsConfiguration.get())),
	mPhysicsBroadphaseInterface(make_unique<btDbvtBroadphase>()),
	mPhysicsWorld(make_unique<btCollisionWorld>(mPhysicsDispatcher.get(), mPhysicsBroadphaseInterface.get(), mPhysicsConfiguration.get())),
	mGround(mScene->createEntity(Ogre::SceneManager::PrefabType::PT_PLANE)),
	mSky(mScene->createEntity(Ogre::SceneManager::PrefabType::PT_CUBE)),
	mArena(mScene->createEntity(Ogre::SceneManager::PrefabType::PT_CUBE)),
	mArenaFence(mScene->createEntity("Fence.mesh")),
	mCastle0(mScene->createEntity("Castle.mesh")),
	mCastle1(mScene->createEntity("Castle.mesh")),
	mPlayer(new Player(this)),
	mRobot(new Robot(this))
{
	// According to OGRE, prefab diameter is 100 units.

	const auto rootNode = mScene->getRootSceneNode();

	mScene->setAmbientLight(Ogre::ColourValue(1.25, 1.25, 1.25, 1.0));

	const auto fakeSun = mScene->createLight();
	fakeSun->setType(Ogre::Light::LightTypes::LT_POINT);
	const auto fakeSunNode = mScene->createSceneNode();
	fakeSunNode->setPosition(0, 16, 0);
	fakeSunNode->attachObject(fakeSun);
	rootNode->addChild(fakeSunNode);

	const auto materialGround = Ogre::MaterialManager::getSingleton().getByName("CC0TexturesGround037_Big");
	const auto materialSky = MaterialConverter::GetMaterial(SolidColorMaterial(Color(0, 1, 1)));
	const auto materialArena = Ogre::MaterialManager::getSingleton().getByName("CC0TexturesGround037_Small");
	const auto materialArenaFence = Ogre::MaterialManager::getSingleton().getByName("CC0TexturesPlanks014");
	const auto materialCastle = Ogre::MaterialManager::getSingleton().getByName("Castle");

	mGround->setMaterial(materialGround);
	const auto groundNode = mScene->createSceneNode();
	groundNode->attachObject(mGround);
	groundNode->setOrientation(Ogre::Quaternion(Ogre::Degree(-90), Ogre::Vector3::UNIT_X));
	groundNode->setScale(32 / 100.0, 32 / 100.0, 1);
	rootNode->addChild(groundNode);

	mArena->setMaterial(materialArena);
	const auto arenaNode = mScene->createSceneNode();
	arenaNode->attachObject(mArena);
	arenaNode->setScale(6 / 100.0, 0.04 / 100.0, 6 / 100.0);
	rootNode->addChild(arenaNode);

	mArenaFence->setMaterial(materialArenaFence);
	const auto arenaFenceNode = mScene->createSceneNode();
	arenaFenceNode->attachObject(mArenaFence);
	//arenaFenceNode->setScale(0.5, 1, 0.5);
	rootNode->addChild(arenaFenceNode);

	mCastle0->setMaterial(materialCastle);
	const auto castle0Node = mScene->createSceneNode();
	castle0Node->attachObject(mCastle0);
	castle0Node->setPosition(-25, 0, 25);
	castle0Node->setScale(2, 2, 2);
	rootNode->addChild(castle0Node);

	mCastle1->setMaterial(materialCastle);
	const auto castle1Node = mScene->createSceneNode();
	castle1Node->attachObject(mCastle1);
	castle1Node->setPosition(25, 0, -25);
	castle1Node->setScale(2, 2, 2);
	rootNode->addChild(castle1Node);

	rootNode->addChild(mRobot->mNode);

	mRobot->SetPose(Pose(0*m, 0*m, -1.12*m, roty_quat(half_tau)));

	Ogre::Root::getSingleton().addFrameListener(this);
}

World::~World()
{
}

void World::Update(quantity<si::time> timeDelta)
{
	mRobot->Update(timeDelta);
}

bool World::frameStarted(const Ogre::FrameEvent& evt)
{
	Update(evt.timeSinceLastFrame  * si::seconds);

	return true;
}
