/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
		AddEffectiveIsPresentedChangedHandler(bind(&PointLight::HandleEffectiveIsPresentedChanged, this, _1));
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

void PointLight::HandleEffectiveIsPresentedChanged(bool newIsPresented)
{
	const auto sceneNode = GetSceneNode();
	
	mOgre->setVisible(newIsPresented);
}
