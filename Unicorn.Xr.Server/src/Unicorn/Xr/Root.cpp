#include "Root.hpp"

#include <OgreSceneNode.h>

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Gestures;

Root::Root(XrSession *session, Ogre::SceneNode *sceneNode) :
	Entity("Root"),
	mSession(session),
	mTheme(sceneNode->getCreator())
{
	mSceneNode = sceneNode;
}

XrSession *Root::GetSession() const
{
	return mSession;
}

const detail::Theme &Root::GetTheme() const
{
	return mTheme;
}

void Root::HandleSceneChanged()
{
	// TODO: Assert fail.
}
