#include "TextureUnitState.hpp"

#include <OgreTextureManager.h>

using namespace std;
using namespace Kros::XrUi::Scenes;

TextureUnitState::TextureUnitState() :
	Sampler(Ogre::TextureManager::getSingleton().getDefaultSampler())
{
}
