#ifndef Unicorn_Sdk_Simulator_Cursor_hpp
#define Unicorn_Sdk_Simulator_Cursor_hpp

#include <Unicorn/Xr/MovableEntity.hpp>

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
			std::shared_ptr<Xr::detail::Parts::Cube> mCube;

			void UpdateMode();
	};
}

#endif
