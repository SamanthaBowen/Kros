#ifndef Kros_XrUi_Light_hpp
#define Kros_XrUi_Light_hpp

#include "MovableEntity.hpp"

namespace Ogre
{
	class Light;
}

namespace Kros::XrUi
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

			boost::signals2::scoped_connection mIsPresentedEffectiveChangedConnection;

			void InitializeOgre();

			void HandleEffectiveIsPresentedChanged(bool oldIsPresented, bool newIsPresented);
	};
}

#endif
