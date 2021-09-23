#include "TextureWindowMaterial.hpp"

#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

using namespace std;
using namespace Kros::XrUi::Scenes;

TextureWindowMaterial::TextureWindowMaterial() :
	TextureWindowMaterial(make_shared<TextureUnitView>())
{
}

shared_ptr<TextureUnitView> TextureWindowMaterial::GetTextureUnitView() const
{
	return mTextureUnitView;
}

namespace
{
	unordered_map<TextureWindowMaterial, weak_ptr<Ogre::Material>> gMaterials;
}

shared_ptr<Ogre::Material> TextureWindowMaterial::GetOgreMaterial() const
{
	if (gMaterials.count(*this))
	{
		if (const auto mat = gMaterials.at(*this).lock())
			return mat;
		else
			gMaterials.erase(*this);
	}

	vector<TextureWindowMaterial> keysToRemove;

	for (const auto& matByKey : gMaterials)
	{
		if (matByKey.second.expired())
			keysToRemove.push_back(matByKey.first);
	}

	for (const auto& key : keysToRemove)
		gMaterials.erase(key);

	const auto mat = GenerateOgreMaterial();
	gMaterials.emplace(*this, mat);
	return mat;
}

shared_ptr<Ogre::Material> TextureWindowMaterial::GenerateOgreMaterial() const
{
	string materialName = "Kros_XrUi_Mat_UnlitTexture_";
	materialName += to_string(uintptr_t(mTextureUnitView.get()));
	
	auto mat = Ogre::MaterialManager::getSingleton().create(move(materialName), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);

	auto p0 = mat->getTechnique(0)->getPass(0);
	mTextureUnitView->AddOgre(mat, 0, 0);
	p0->setIlluminationStage(Ogre::IS_AMBIENT);
	p0->setVertexProgram("LayerPreview_v");
	p0->setFragmentProgram("LayerPreview_f");
	p0->setCullingMode(Ogre::CullingMode::CULL_NONE);
	p0->setSceneBlending(Ogre::SBT_TRANSPARENT_ALPHA);
	p0->setDepthWriteEnabled(false);

	return mat;
}
