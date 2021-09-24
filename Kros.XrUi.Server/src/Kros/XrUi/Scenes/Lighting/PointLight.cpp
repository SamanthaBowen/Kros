#include "PointLight.hpp"

#include <OgreLight.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

using namespace std;
using namespace std::placeholders;
using namespace boost::units;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Scenes;

PointLight::PointLight() :
	PointLight("Unnamed Point Light")
{
}

PointLight::PointLight(utf8 name) :
	MovableEntity(move(name)),
	mColor(1, 1, 1),
	mAttenuation(1, 0, 1),
	mMaxDistance(8 * si::meters)
{
	const auto sceneNode = GetSceneNode();
	
	mOgre = sceneNode->getCreator()->createLight();
	sceneNode->attachObject(mOgre);
	mOgre->setVisible(false);

	mOgre->setType(Ogre::Light::LT_POINT);
	UpdateColor();
	UpdateAttenuation();

	mIsPresentedEffectiveChangedConnection =
		AddEffectiveIsPresentedChangedHandler(bind(&PointLight::HandleEffectiveIsPresentedChanged, this, _1, _2));
}

void PointLight::SetColor(Color color)
{
	mColor = color;
	UpdateColor();
}

void PointLight::SetAttenuation(LightAttenuation attenuation)
{
	mAttenuation = attenuation;
	UpdateAttenuation();
}

void PointLight::SetMaxDistance(Geometry::Length maxDistance)
{
	mMaxDistance = maxDistance;
	UpdateAttenuation();
}

namespace
{
	Ogre::ColourValue ToOgre(Colora color)
	{
		return
			Ogre::ColourValue(color.Red, color.Green, color.Blue, color.Alpha);
	}
}

void PointLight::UpdateColor()
{
	mOgre->setDiffuseColour(ToOgre(mColor));
	mOgre->setSpecularColour(ToOgre(mColor));
}

void PointLight::UpdateAttenuation()
{
	mOgre->setAttenuation
	(
		mMaxDistance.value(),
		mAttenuation.Constant,
		mAttenuation.Linear,
		mAttenuation.Quadratic
	);
}

void PointLight::HandleEffectiveIsPresentedChanged(bool oldIsPresented, bool newIsPresented)
{
	const auto sceneNode = GetSceneNode();
	
	mOgre->setVisible(newIsPresented);
}
