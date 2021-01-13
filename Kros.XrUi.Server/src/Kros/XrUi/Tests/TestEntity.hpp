#ifndef Unicorn_Xr_TestEntity_hpp
#define Unicorn_Xr_TestEntity_hpp

#include "Unicorn/Xr/MovableEntity.hpp"

namespace Unicorn::Xr::detail::Parts
{
	class Cube;
}

namespace Unicorn::Xr::Tests
{
	class TestEntity :
		public MovableEntity
	{
		public:
			TestEntity(int extra = 0);
			~TestEntity();
		protected:
			virtual void HandleThemeChanged() override;
		private:
			std::unique_ptr<detail::Parts::Cube> mCube;
	};
}

#endif
