#include "SceneImpl.hpp"

#include <OgreRoot.h>

using namespace std;
using namespace Kros::XrUi::Scenes::detail;

OgreClassic::SceneImpl::SceneImpl(OgreClassicRenderer* renderer, Scene* scene) :
	NodeImpl(renderer),
	mSceneManager(Ogre::Root::getSingleton().createSceneManager()),
	mScene(scene)
{
	mSceneNode = mSceneManager->getRootSceneNode();
	mSceneNode->getUserObjectBindings().setUserAny((OgreClassic::NodeImpl*)(this));
}

void OgreClassic::SceneImpl::GenerateOgre()
{
	throw logic_error("Scene must be root.");
}
