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

#ifndef Kros_XrUi_Scenes_Lighting_PointLight_hpp
#define Kros_XrUi_Scenes_Lighting_PointLight_hpp

// TODO: Change from MovableEntity to Node.

#include "Kros/XrUi/MovableEntity.hpp"

#include "LightAttenuation.hpp"

namespace Ogre
{
	class Light;
}

namespace Kros::XrUi::Scenes
{
	//! \brief Programmer controlled virtual point light.
	class PointLight :
		public MovableEntity
	{
		public:
			PointLight();
			PointLight(Utils::Text::utf8 name);

			virtual ~PointLight() = default;

			void SetColor(Aux::Graphics::Colors::Color color);
			void SetAttenuation(LightAttenuation attenuation);
			void SetMaxDistance(Geometry::Length maxDistance);
		private:
			Aux::Graphics::Colors::Color mColor;
			LightAttenuation mAttenuation;
			Geometry::Length mMaxDistance;

			Ogre::Light* mOgre;

			boost::signals2::scoped_connection mIsPresentedEffectiveChangedConnection;

			void UpdateColor();
			void UpdateAttenuation();
			void HandleEffectiveIsPresentedChanged(bool newIsPresented);
	};
}

#endif
