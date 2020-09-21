#include "World.hpp"

#include <OgreRoot.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>

#include <Unicorn/Xr/Styling/SolidColorMaterial.hpp>

#include <iostream>

using namespace std;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Sdk::Simulator::Mockups::VrGame;

namespace
{
	Ogre::ColourValue ToOgre(Colora color)
	{
		return Ogre::ColourValue(color.Red, color.Green, color.Blue, color.Alpha);
	}
	
	unordered_map<SolidColorMaterial, shared_ptr<Ogre::Material>> gMaterials;
	
	shared_ptr<Ogre::Material> GenerateMaterial(const SolidColorMaterial &solidColorMaterial)
	{
		string materialName = "Unicorn_Sdk_Simulator_Mat_SolidColor_";
		materialName += to_string(gMaterials.size());
		
		auto mat = Ogre::MaterialManager::getSingleton().create(move(materialName), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

		auto technique0 = mat->getTechnique(0);
		
		const auto emissive = ToOgre(solidColorMaterial.GetColor());
		
		auto pass0 = technique0->getPass(0);
		pass0->setIlluminationStage(Ogre::IS_AMBIENT);
		pass0->setEmissive(emissive);
		pass0->setAmbient(Ogre::ColourValue(0, 0, 0, 0));
		pass0->setVertexProgram("PrePhong_v");
		pass0->setFragmentProgram("PrePhong_f");
		
		// TODO: Threshold
		if (emissive.a < 0.9375)
		{
			pass0->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
			pass0->setDepthWriteEnabled(false);
		}
		
		gMaterials.emplace(solidColorMaterial, mat);
		return mat;
	}

	shared_ptr<Ogre::Material> GetMaterial(const SolidColorMaterial &solidColorMaterial)
	{
		if (gMaterials.count(solidColorMaterial))
			return gMaterials.at(solidColorMaterial);
		else
			return GenerateMaterial(solidColorMaterial);
	}
}

World::World() :
	mScene(Ogre::Root::getSingleton().createSceneManager()),
	mGround(mScene->createEntity(Ogre::SceneManager::PrefabType::PT_PLANE)),
	mSky(mScene->createEntity(Ogre::SceneManager::PrefabType::PT_CUBE)),
	mArena(mScene->createEntity(Ogre::SceneManager::PrefabType::PT_CUBE)),
	mCastle0(mScene->createEntity(Ogre::SceneManager::PrefabType::PT_CUBE)),
	mCastle1(mScene->createEntity(Ogre::SceneManager::PrefabType::PT_CUBE))
{
	// According to OGRE, prefab diameter is 100 units.

	const auto rootNode = mScene->getRootSceneNode();

	const auto materialGround = GetMaterial(SolidColorMaterial(Color(0, 1, 0)));
	const auto materialSky = GetMaterial(SolidColorMaterial(Color(0, 1, 1)));
	const auto materialArena = GetMaterial(SolidColorMaterial(Color(1, 1, 0)));
	const auto materialCastle = GetMaterial(SolidColorMaterial(Color(0.5, 0.5, 0.5)));

	mGround->setMaterial(materialGround);
	const auto groundNode = mScene->createSceneNode();
	groundNode->attachObject(mGround);
	groundNode->setOrientation(Ogre::Quaternion(Ogre::Degree(-90), Ogre::Vector3::UNIT_X));
	groundNode->setScale(16 / 100.0, 16 / 100.0, 1);
	rootNode->addChild(groundNode);

	mArena->setMaterial(materialArena);
	const auto arenaNode = mScene->createSceneNode();
	arenaNode->attachObject(mArena);
	arenaNode->setScale(2 / 100.0, 0.04 / 100.0, 2 / 100.0);
	rootNode->addChild(arenaNode);

	mCastle0->setMaterial(materialCastle);
	const auto castle0Node = mScene->createSceneNode();
	castle0Node->attachObject(mCastle0);
	castle0Node->setPosition(8, 3, 8);
	castle0Node->setScale(6 / 100.0, 6 / 100.0, 6 / 100.0);
	rootNode->addChild(castle0Node);

	mCastle1->setMaterial(materialCastle);
	const auto castle1Node = mScene->createSceneNode();
	castle1Node->attachObject(mCastle1);
	castle1Node->setPosition(-8, 3, -8);
	castle1Node->setScale(6 / 100.0, 6 / 100.0, 6 / 100.0);
	rootNode->addChild(castle1Node);
}
