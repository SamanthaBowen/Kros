#include "PhongTexturesMaterial.hpp"

#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

using namespace std;
using namespace Kros::XrUi::Scenes;

PhongTexturesMaterial::PhongTexturesMaterial
(
	shared_ptr<TextureUnitView> normal,
	shared_ptr<TextureUnitView> emissive,
	shared_ptr<TextureUnitView> ambient,
	shared_ptr<TextureUnitView> diffuse,
	shared_ptr<TextureUnitView> specular,
	double specularShininess
) :
	mNormal(move(normal)),
	mEmissive(move(emissive)),
	mAmbient(move(ambient)),
	mDiffuse(move(diffuse)),
	mSpecular(move(specular)),
	mSpecularShininess(specularShininess)
{
}

shared_ptr<Ogre::Material> PhongTexturesMaterial::GenerateOgreMaterial() const
{
	static size_t index = 0;

	string materialName = "Kros_XrUi_Mat_PhongTextures_";
	materialName += to_string(index++);
	
	auto mat = Ogre::MaterialManager::getSingleton().create(move(materialName), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
	const auto t0 = mat->getTechnique(0);

	const auto prephong = t0->getPass(0);
	prephong->setVertexProgram("PrephongTex_v");
	prephong->setFragmentProgram("PrephongTex_f");

	mEmissive->AddOgre(mat, 0, prephong->getIndex());
	mAmbient->AddOgre(mat, 0, prephong->getIndex());

	const auto phong = t0->createPass();
	phong->setIlluminationStage(Ogre::IS_PER_LIGHT);
	phong->setIteratePerLight(true);
	phong->setSceneBlending(Ogre::SBT_ADD);
	phong->setVertexProgram("PhongTex_v");
	phong->setFragmentProgram("PhongTex_f");
	phong->setShininess(mSpecularShininess);

	mNormal->AddOgre(mat, 0, phong->getIndex());
	mDiffuse->AddOgre(mat, 0, phong->getIndex());
	mSpecular->AddOgre(mat, 0, phong->getIndex());
	
	return mat;
}

shared_ptr<Ogre::Material> PhongTexturesMaterial::GetOgreMaterial() const
{
	// TODO: Internal MaterialHandle?
	static unordered_map<PhongTexturesMaterial, shared_ptr<Ogre::Material>> sMaterials;

	if (sMaterials.count(*this))
		return sMaterials.at(*this);
	else
		return sMaterials.emplace(*this, GenerateOgreMaterial()).first->second;
}
