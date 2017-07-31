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

	AddParentChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			if (n)
				throw logic_error("Root can not have a parent.");
		}
	);
}

XrSession *Root::GetSession() const
{
	return mSession;
}

const detail::Theme &Root::GetTheme() const
{
	return mTheme;
}
