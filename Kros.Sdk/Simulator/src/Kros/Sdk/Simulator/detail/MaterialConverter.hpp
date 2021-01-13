#ifndef Unicorn_Sdk_Simulator_detail_MaterialConverter_hpp
#define Unicorn_Sdk_Simulator_detail_MaterialConverter_hpp

#include <OgreMaterial.h>

#include <Unicorn/Xr/Styling/SolidColorMaterial.hpp>
#include <Unicorn/Xr/Styling/PhongMaterial.hpp>

namespace Unicorn::Sdk::Simulator::detail
{
	namespace MaterialConverter
	{
		std::shared_ptr<Ogre::Material> GetMaterial(const Xr::Styling::SolidColorMaterial &material);
		std::shared_ptr<Ogre::Material> GetMaterial(const Xr::Styling::PhongMaterial &material);
	}
}

#endif
