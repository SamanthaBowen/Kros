#ifndef Unicorn_Xr_Light_hpp
#define Unicorn_Xr_Light_hpp

#include "MovableEntity.hpp"

namespace Ogre
{
	class Light;
}

namespace Unicorn::Xr
{
	/*!
		\brief Programmer controlled virtual light.
	*/
	class Light final :
		public MovableEntity
	{
		public:
			Light();
			Light(Utils::Text::utf8 name);

			virtual ~Light() = default;
		private:
			Ogre::Light *mLight;
			bool mIsLightAttached;

			void InitializeOgre();
			void UpdateAttachment();

			virtual void HandleEffectiveIsPresentedChanged(bool oldIsPresented, bool newIsPresented) override;
	};
}

#endif
