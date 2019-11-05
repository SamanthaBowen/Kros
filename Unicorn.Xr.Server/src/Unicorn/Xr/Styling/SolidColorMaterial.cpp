#include "SolidColorMaterial.hpp"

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
	
	unordered_map<SolidColorMaterial, shared_ptr<Ogre::Material>> gMaterials;
	
	shared_ptr<Ogre::Material> GenerateMaterial(const SolidColorMaterial &solidColorMaterial)
	{
		string materialName = "Unicorn_Xr_Mat_SolidColor_";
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
}

shared_ptr<Ogre::Material> SolidColorMaterial::GetOgreMaterial() const
{
	if (gMaterials.count(*this))
		return gMaterials.at(*this);
	else
		return GenerateMaterial(*this);
}
