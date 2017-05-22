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
			TestEntity(int extra = 15, float alpha = 1.0);
		protected:
			virtual void UpdateSceneNode() override;
		private:
			float mAlpha;
	};
}
}

#endif
