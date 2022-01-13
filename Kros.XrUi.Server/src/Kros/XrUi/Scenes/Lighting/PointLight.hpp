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
			void HandleEffectiveIsPresentedChanged(bool oldIsPresented, bool newIsPresented);
	};
}

#endif
