#include "Material.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;

shared_ptr<Ogre::Material> Material::GetOgreMaterial() const
{
	return GetForwardShadingMaterial().GetOgreMaterial();
}
