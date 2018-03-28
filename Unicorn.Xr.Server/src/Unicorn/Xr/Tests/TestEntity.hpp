#ifndef Unicorn_Xr_TestEntity_hpp
#define Unicorn_Xr_TestEntity_hpp

#include "Unicorn/Xr/MovableEntity.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Tests
{
	class TestEntity :
		public MovableEntity
	{
		public:
			TestEntity(int extra = 15);
		protected:
			virtual void HandleSceneChanged() override;
	};
}
}
}

#endif
