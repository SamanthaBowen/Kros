#ifndef Kros_Sdk_Simulator_detail_MaterialConverter_hpp
#define Kros_Sdk_Simulator_detail_MaterialConverter_hpp

#include <OgreMaterial.h>

#include <Kros/XrUi/Styling/SolidColorMaterial.hpp>
#include <Kros/XrUi/Styling/PhongMaterial.hpp>

namespace Kros::Sdk::Simulator::detail
{
	namespace MaterialConverter
	{
		std::shared_ptr<Ogre::Material> GetMaterial(const XrUi::Styling::SolidColorMaterial &material);
		std::shared_ptr<Ogre::Material> GetMaterial(const XrUi::Styling::PhongMaterial &material);
	}
}

#endif
