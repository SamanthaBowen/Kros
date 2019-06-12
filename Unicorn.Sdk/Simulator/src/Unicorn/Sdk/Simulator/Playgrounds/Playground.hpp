#ifndef Unicorn_Sdk_Simulator_Playgrounds_Playground_hpp
#define Unicorn_Sdk_Simulator_Playgrounds_Playground_hpp

#include <Unicorn/Xr/MovableEntity.hpp>
#include <Unicorn/Xr/Geolocation/Earth.hpp>

#include "Unicorn/Sdk/Simulator/Viewers/SimulatorViewer.hpp"
#include "Unicorn/Sdk/Simulator/Controllers/LeapMotionV2.hpp"

namespace Unicorn::Sdk::Simulator
{
	namespace Playgrounds
	{
		class Playground :
			public Xr::MovableEntity
		{
			public:
				Playground(Xr::Geolocation::Earth *earth, Viewers::SimulatorViewer *viewer);
			private:
				Controllers::LeapMotionV2 mSkeletonController;
		};
	}
}

#endif
