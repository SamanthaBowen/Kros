#ifndef Unicorn_Xr_Reference_HumanDummy_hpp
#define Unicorn_Xr_Reference_HumanDummy_hpp

#include "Unicorn/Xr/Entity.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Reference
{
	class HumanDummy :
		public Entity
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
