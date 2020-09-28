#include "World.hpp"

#include <OgreRoot.h>
#include <OgreMaterialManager.h>
#include <OgreMeshManager.h>
#include <OgreTechnique.h>

#include <Unicorn/Xr/Styling/SolidColorMaterial.hpp>
#include <Unicorn/Xr/Styling/PhongMaterial.hpp>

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
	
	unordered_map<SolidColorMaterial, shared_ptr<Ogre::Material>> gMaterialsSolidColor;
	unordered_map<PhongMaterial, shared_ptr<Ogre::Material>> gMaterialsPhong;
	
	shared_ptr<Ogre::Material> GenerateMaterial(const SolidColorMaterial &solidColorMaterial)
	{
		string materialName = "Unicorn_Sdk_Simulator_Mat_SolidColor_";
		materialName += to_string(gMaterialsSolidColor.size());
		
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
		
		gMaterialsSolidColor.emplace(solidColorMaterial, mat);
		return mat;
	}

	shared_ptr<Ogre::Material> GenerateMaterial(const PhongMaterial &phongMaterial)
	{
		string materialName = "Unicorn_Sdk_Simulator_Mat_Phong_";
		materialName += to_string(gMaterialsPhong.size());
		
		auto mat = Ogre::MaterialManager::getSingleton().create(move(materialName), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

		auto technique0 = mat->getTechnique(0);
		
		const auto emissive = ToOgre(phongMaterial.GetEmissiveColor());
		
		auto pass0 = technique0->getPass(0);
		pass0->setIlluminationStage(Ogre::IS_AMBIENT);
		pass0->setAmbient(ToOgre(phongMaterial.GetAmbientColor()));
		pass0->setEmissive(emissive);
		pass0->setVertexProgram("PrePhong_v");
		pass0->setFragmentProgram("PrePhong_f");
		
		// TODO: Threshold
		if (emissive.a < 0.9375)
		{
			pass0->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
			pass0->setDepthWriteEnabled(false);
		}
		
		auto pass1 = technique0->createPass();
		pass1->setIlluminationStage(Ogre::IS_PER_LIGHT);
		pass1->setIteratePerLight(true);
		pass1->setSceneBlending(Ogre::SBT_ADD);
		pass1->setDiffuse(ToOgre(phongMaterial.GetDiffuseColor()));
		pass1->setSpecular(ToOgre(phongMaterial.GetSpecularColor()));
		pass1->setShininess(phongMaterial.GetSpecularShininess());
		pass1->setVertexProgram("Phong_v");
		pass1->setFragmentProgram("Phong_f");

		gMaterialsPhong.emplace(phongMaterial, mat);
		return mat;
	}

	shared_ptr<Ogre::Material> GetMaterial(const SolidColorMaterial &material)
	{
		if (gMaterialsSolidColor.count(material))
			return gMaterialsSolidColor.at(material);
		else
			return GenerateMaterial(material);
	}

	shared_ptr<Ogre::Material> GetMaterial(const PhongMaterial &material)
	{
		if (gMaterialsPhong.count(material))
			return gMaterialsPhong.at(material);
		else
			return GenerateMaterial(material);
	}
}

World::World() :
	mScene(Ogre::Root::getSingleton().createSceneManager()),
	mGround(mScene->createEntity(Ogre::SceneManager::PrefabType::PT_PLANE)),
	mSky(mScene->createEntity(Ogre::SceneManager::PrefabType::PT_CUBE)),
	mArena(mScene->createEntity(Ogre::SceneManager::PrefabType::PT_CUBE)),
	mArenaFence(mScene->createEntity("Fence.mesh")),
	mCastle0(mScene->createEntity("Castle.mesh")),
	mCastle1(mScene->createEntity("Castle.mesh"))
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
	const auto materialSky = GetMaterial(SolidColorMaterial(Color(0, 1, 1)));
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
	castle0Node->setPosition(25, 0, 25);
	castle0Node->setScale(2, 2, 2);
	rootNode->addChild(castle0Node);

	mCastle1->setMaterial(materialCastle);
	const auto castle1Node = mScene->createSceneNode();
	castle1Node->attachObject(mCastle1);
	castle1Node->setPosition(-25, 0, -25);
	castle1Node->setScale(2, 2, 2);
	rootNode->addChild(castle1Node);
}
