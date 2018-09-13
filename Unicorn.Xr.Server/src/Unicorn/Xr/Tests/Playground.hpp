#ifndef Unicorn_Xr_Tests_Playground_hpp
#define Unicorn_Xr_Tests_Playground_hpp

#include "Unicorn/Xr/Entity.hpp"

namespace Unicorn::Xr
{
	class Viewer;

	namespace Geolocation
	{
		class Earth;
	}

	namespace Tests
	{
		class Playground :
			public Entity
		{
			public:
				Playground(std::shared_ptr<Geolocation::Earth> earth, std::shared_ptr<Viewer> viewer);
		};
	}
}

#endif
