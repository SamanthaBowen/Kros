#ifndef Unicorn_Xr_Cursor_hpp
#define Unicorn_Xr_Cursor_hpp

#include "MovableEntity.hpp"

namespace Ogre
{
	class SceneNode;
	class Entity;
}

namespace Unicorn
{
	namespace Xr
	{
		namespace detail
		{
		namespace Parts
		{
			class Cube;
		}
		}

		class Cursor :
			public MovableEntity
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
				virtual void HandleThemeChanged() override;
			private:
				Mode mMode;
				std::shared_ptr<detail::Parts::Cube> mCube;

				void UpdateMode();
		};
	}
}

#endif
