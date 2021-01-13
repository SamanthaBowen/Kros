#ifndef Kros_Sdk_Simulator_Playgrounds_Playground_hpp
#define Kros_Sdk_Simulator_Playgrounds_Playground_hpp

#include <Kros/XrUi/MovableEntity.hpp>
#include <Kros/XrUi/Geolocation/Earth.hpp>

#include "Kros/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

namespace Kros::Sdk::Simulator
{
	namespace Playgrounds
	{
		class Playground :
			public XrUi::MovableEntity
		{
			public:
				Playground(XrUi::Geolocation::Earth *earth, Viewers::SimulatorViewer *viewer);
		};
	}
}

#endif
