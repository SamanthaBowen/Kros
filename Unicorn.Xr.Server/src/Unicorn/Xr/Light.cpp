#include "Light.hpp"

#include <OgreLight.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Xr;

Light::Light() :
	Light("Unnamed Light")
{
}

Light::Light(utf8 name) :
	MovableEntity(move(name)),
	mIsLightAttached(false)
{
	InitializeOgre();
	
	mParentChangedConnection = AddParentChangedHandler(bind(&Light::UpdateAttachment, this));
	mVisibleEffectiveChangedConnection = mVisibleEffectiveChanged.connect(bind(&Light::UpdateAttachment, this));
}

void Light::InitializeOgre()
{
	const auto sceneNode = GetSceneNode();
	
	mLight = sceneNode->getCreator()->createLight();
	
	// TODO: Allow Configuration.
	mLight->setType(Ogre::Light::LT_POINT);
	mLight->setAttenuation(8.0, 1.0, 0.0, 1.0);
	mLight->setDiffuseColour(1.0, 1.0, 1.0);
	mLight->setSpecularColour(1.0, 1.0, 1.0);
}

void Light::UpdateAttachment()
{
	const auto sceneNode = GetSceneNode();
	
	if ((GetRoot() != nullptr) and GetEffectiveVisible())
	{
		if (!mIsLightAttached)
		{
			sceneNode->attachObject(mLight);
			mIsLightAttached = true;
		}
	}
	else
	{
		if (mIsLightAttached)
		{
			sceneNode->detachObject(mLight);
			mIsLightAttached = false;
		}
	}
}
