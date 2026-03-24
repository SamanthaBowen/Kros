/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "MaterialConverter.hpp"

#include <OgreMaterialManager.h>
#include <OgreTechnique.h>

using namespace std;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Scenes;
using namespace Kros::Sdk::Simulator::detail;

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
		string materialName = "Kros_Sdk_Simulator_Mat_SolidColor_";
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
		string materialName = "Kros_Sdk_Simulator_Mat_Phong_";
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
}

shared_ptr<Ogre::Material> MaterialConverter::GetMaterial(const SolidColorMaterial &material)
{
	if (gMaterialsSolidColor.count(material))
		return gMaterialsSolidColor.at(material);
	else
		return GenerateMaterial(material);
}

shared_ptr<Ogre::Material> MaterialConverter::GetMaterial(const PhongMaterial &material)
{
	if (gMaterialsPhong.count(material))
		return gMaterialsPhong.at(material);
	else
		return GenerateMaterial(material);
}
