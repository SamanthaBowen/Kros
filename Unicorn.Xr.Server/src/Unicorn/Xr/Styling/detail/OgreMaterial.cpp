#include "OgreMaterial.hpp"

using namespace std;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Styling::detail;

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
