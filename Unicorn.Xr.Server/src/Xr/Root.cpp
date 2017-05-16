#include "Root.hpp"

using namespace Unicorn::Xr;

Root::Root(Ogre::SceneNode *sceneNode) :
	Entity("Root")
{
	mSceneNode = sceneNode;
}

void Root::UpdateSceneNode()
{
	// TODO: Assert fail.
}
