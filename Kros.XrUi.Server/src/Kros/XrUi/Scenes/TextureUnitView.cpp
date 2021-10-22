#include "TextureUnitView.hpp"

#include <OgreMaterial.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <OgreTextureUnitState.h>

#include "Kros/XrUi/detail/OgreConvert.hpp"

using namespace std;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Scenes;

TextureUnitView::TextureUnitView()
{
}

TextureUnitView::TextureUnitView(TextureUnitViewState state) :
	mState(move(state))
{
}

TextureUnitView::TextureUnitView(TextureUnitState unitState, TextureTransform transform) :
	TextureUnitView(TextureUnitViewState { move(unitState), move(transform) })
{
}

TextureUnitViewState TextureUnitView::GetState() const
{
	return mState;
}

void TextureUnitView::SetState(const TextureUnitViewState &state)
{
	mState = state;

	for (auto &ogre : mOgres)
		UpdateOgre(ogre.get());
}

Ogre::TextureUnitState* TextureUnitView::AddOgre(std::shared_ptr<Ogre::Material> material, size_t technique, size_t pass)
{
	auto* ogre = material->getTechnique(technique)->getPass(pass)->createTextureUnitState();
	mOgres.push_back(shared_ptr<Ogre::TextureUnitState>(material, ogre));
	UpdateOgre(ogre);

	return ogre;
}

void TextureUnitView::UpdateOgre(Ogre::TextureUnitState* ogre)
{
	ogre->setTexture(mState.TextureUnit.Texture.GetOgre());
	ogre->setSampler(mState.TextureUnit.Sampler.GetOgre());
	ogre->setTextureTransform(ToOgre(mState.Transform.GetCoordinateTransform()));
}
