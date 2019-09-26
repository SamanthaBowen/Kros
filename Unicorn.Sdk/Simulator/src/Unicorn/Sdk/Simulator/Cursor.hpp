#ifndef Unicorn_Sdk_Simulator_Cursor_hpp
#define Unicorn_Sdk_Simulator_Cursor_hpp

#include <Unicorn/Xr/MovableEntity.hpp>

namespace Ogre
{
	class Light;
}

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
}

namespace Unicorn::Sdk::Simulator
{
	class Cursor :
		public Xr::MovableEntity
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
			std::unique_ptr<Xr::detail::Parts::Cube> mCube;
			Ogre::Light *mLight;

			void InitializeOgre();
			void UpdateMode();
	};
}

#endif
