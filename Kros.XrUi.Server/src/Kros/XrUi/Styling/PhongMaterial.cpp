#include "PhongMaterial.hpp"

#include <unordered_map>

#include <OgreMaterial.h>
#include <OgreMaterialManager.h>
#include <OgreTechnique.h>
#include <OgrePass.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Styling;

namespace
{
	Ogre::ColourValue ToOgre(Colora color)
	{
		return Ogre::ColourValue(color.Red, color.Green, color.Blue, color.Alpha);
	}
	
	unordered_map<PhongMaterial, shared_ptr<Ogre::Material>> gMaterials;
	
	shared_ptr<Ogre::Material> GenerateMaterial(const PhongMaterial &phongMaterial)
	{
		string materialName = "Unicorn_Xr_Mat_Phong_";
		materialName += to_string(gMaterials.size());
		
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

		gMaterials.emplace(phongMaterial, mat);
		return mat;
	}
}

shared_ptr<Ogre::Material> PhongMaterial::GetOgreMaterial() const
{
	if (gMaterials.count(*this))
		return gMaterials.at(*this);
	else
		return GenerateMaterial(*this);
}
