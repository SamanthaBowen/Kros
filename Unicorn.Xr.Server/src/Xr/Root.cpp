#include "Root.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Gestures;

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
