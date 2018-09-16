#ifndef Unicorn_Sdk_Simulator_Playgrounds_Playground_hpp
#define Unicorn_Sdk_Simulator_Playgrounds_Playground_hpp

#include <Unicorn/Xr/MovableEntity.hpp>
#include <Unicorn/Xr/Geolocation/Earth.hpp>

#include "Unicorn/Sdk/Simulator/Viewers/Viewer.hpp"

namespace Unicorn::Sdk::Simulator
{
	namespace Playgrounds
	{
		class Playground :
			public Xr::MovableEntity
		{
			public:
				Playground(std::shared_ptr<Xr::Geolocation::Earth> earth, std::shared_ptr<Viewers::Viewer> viewer);
		};
	}
}

#endif
