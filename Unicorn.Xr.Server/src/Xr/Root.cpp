#include "Root.hpp"

using namespace Unicorn::Xr;

Root::Root(Ogre::SceneNode *sceneNode) :
	Entity("Root"),
	mTheme(sceneNode->getCreator())
{
	mSceneNode = sceneNode;
}

detail::Theme &Root::GetTheme()
{
	return mTheme;
}

void Root::UpdateSceneNode()
{
	// TODO: Assert fail.
}
