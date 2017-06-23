#ifndef Unicorn_Xr_Tests_Playground_hpp
#define Unicorn_Xr_Tests_Playground_hpp

#include "../Entity.hpp"

namespace Unicorn
{
	namespace Xr
	{
		namespace Tests
		{
			class Playground :
				public Entity
			{
				public:
					Playground(std::shared_ptr<Entity> poseTracked = nullptr);
			};
		}
	}
}

#endif
