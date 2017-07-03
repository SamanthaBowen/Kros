#ifndef Unicorn_Xr_TestEntity_hpp
#define Unicorn_Xr_TestEntity_hpp

#include "Entity.hpp"

namespace Unicorn
{
namespace Xr
{
	class TestEntity :
		public Entity
	{
		public:
			TestEntity(int extra = 15);
		protected:
			virtual void HandleSceneChanged() override;
	};
}
}

#endif
