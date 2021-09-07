#ifndef Kros_Sdk_Simulator_detail_MaterialConverter_hpp
#define Kros_Sdk_Simulator_detail_MaterialConverter_hpp

#include <OgreMaterial.h>

#include <Kros/XrUi/Scenes/Materials/SolidColorMaterial.hpp>
#include <Kros/XrUi/Scenes/Materials/PhongMaterial.hpp>

namespace Kros::Sdk::Simulator::detail
{
	namespace MaterialConverter
	{
		std::shared_ptr<Ogre::Material> GetMaterial(const XrUi::Scenes::SolidColorMaterial &material);
		std::shared_ptr<Ogre::Material> GetMaterial(const XrUi::Scenes::PhongMaterial &material);
	}
}

#endif
