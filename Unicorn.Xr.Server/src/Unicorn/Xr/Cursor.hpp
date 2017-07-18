#ifndef Unicorn_Xr_Cursor_hpp
#define Unicorn_Xr_Cursor_hpp

#include "Entity.hpp"

namespace Ogre
{
	class SceneNode;
	class Entity;
}

namespace Unicorn
{
	namespace Xr
	{
		class Cursor :
			public Entity
		{
			public:
				enum class Mode
				{
					Normal,
					Push
				};

				Cursor();

				Mode GetMode() const;
				void SetMode(Mode mode);
			protected:
				virtual void HandleSceneChanged() override;
			private:
				Mode mMode;
				Ogre::SceneNode *mOgreInner;
				Ogre::Entity *mOgreEntity;

				void UpdateMode();
		};
	}
}

#endif
