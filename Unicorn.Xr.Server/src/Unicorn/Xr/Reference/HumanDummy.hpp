#ifndef Unicorn_Xr_Reference_HumanDummy_hpp
#define Unicorn_Xr_Reference_HumanDummy_hpp

#include "Unicorn/Xr/MovableEntity.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Reference
{
	class HumanDummy :
		public MovableEntity
	{
		public:
			HumanDummy();
		protected:
			virtual void HandleSceneChanged() override;
	};
}
}
}

#endif
