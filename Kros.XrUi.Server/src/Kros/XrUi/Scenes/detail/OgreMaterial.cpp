#include "OgreMaterial.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::detail;

OgreMaterial::OgreMaterial(shared_ptr<Ogre::Material> internal) :
	mInternal(move(internal))
{
}

OgreMaterial::~OgreMaterial()
{
}

shared_ptr<Ogre::Material> OgreMaterial::GetOgreMaterial() const
{
	return mInternal;
}
