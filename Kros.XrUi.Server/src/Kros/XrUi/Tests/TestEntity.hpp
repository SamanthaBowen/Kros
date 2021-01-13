#ifndef Kros_XrUi_TestEntity_hpp
#define Kros_XrUi_TestEntity_hpp

#include "Kros/XrUi/MovableEntity.hpp"

namespace Kros::XrUi::detail::Parts
{
	class Cube;
}

namespace Kros::XrUi::Tests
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
