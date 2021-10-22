#include "TextureUnitState.hpp"

#include <OgreTextureManager.h>

using namespace std;
using namespace Kros::XrUi::Scenes;

TextureUnitState::TextureUnitState() :
	Sampler(Ogre::TextureManager::getSingleton().getDefaultSampler())
{
}

TextureUnitState::TextureUnitState(ImageHandle texture, SamplerHandle sampler) :
	Texture(move(texture)),
	Sampler(move(sampler))
{
}
