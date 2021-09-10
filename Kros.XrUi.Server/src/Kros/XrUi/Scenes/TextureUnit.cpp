#include "TextureUnit.hpp"

#include <OgreMaterial.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <OgreTextureUnitState.h>

#include "Kros/XrUi/detail/OgreConvert.hpp"

using namespace std;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Scenes;

TextureUnit::TextureUnit()
{
}

TextureUnitState TextureUnit::GetState() const
{
	return mState;
}

void TextureUnit::SetState(const TextureUnitState &state)
{
	mState = state;

	for (auto &ogre : mOgres)
		UpdateOgre(ogre.get());
}

Ogre::TextureUnitState* TextureUnit::AddOgre(std::shared_ptr<Ogre::Material> material, size_t technique, size_t pass)
{
	auto* ogre = material->getTechnique(technique)->getPass(pass)->createTextureUnitState();
	mOgres.push_back(shared_ptr<Ogre::TextureUnitState>(material, ogre));
	UpdateOgre(ogre);

	return ogre;
}

void TextureUnit::UpdateOgre(Ogre::TextureUnitState* ogre)
{
	ogre->setTexture(mState.Texture.GetOgreTexture());
	ogre->setSampler(mState.Sampler.GetOgre());
	ogre->setTextureTransform(ToOgre(mState.Transform.GetCoordinateTransform()));
}
