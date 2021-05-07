#include "Light.hpp"

#include <OgreLight.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace Kros::Utils::Text;
using namespace Kros::XrUi;

Light::Light() :
	Light("Unnamed Light")
{
}

Light::Light(utf8 name) :
	MovableEntity(move(name)),
	mIsLightAttached(false)
{
	InitializeOgre();

	mIsPresentedEffectiveChangedConnection =
		AddEffectiveIsPresentedChangedHandler(bind(&Light::HandleEffectiveIsPresentedChanged, this, _1, _2));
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

void Light::HandleEffectiveIsPresentedChanged(bool oldIsPresented, bool newIsPresented)
{
	const auto sceneNode = GetSceneNode();
	
	if (newIsPresented)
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
