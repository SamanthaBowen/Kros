#include "FallbackMaterial.hpp"

#include "SolidColorMaterial.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Scenes;

ForwardShadingMaterial FallbackMaterial::GetForwardShadingMaterial() const
{
	return SolidColorMaterial(Color(1, 1, 1)).GetForwardShadingMaterial();
}

shared_ptr<Ogre::Material> FallbackMaterial::GetOgreMaterial() const
{
	const Material &material = SolidColorMaterial(Color(1, 1, 1));

	return material.GetOgreMaterial();
}
