#ifndef Unicorn_Sdk_Simulator_Playgrounds_FpsSign_hpp
#define Unicorn_Sdk_Simulator_Playgrounds_FpsSign_hpp

#include <Unicorn/Xr/Widgets/Features/Label.hpp>

#include "Unicorn/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

namespace Unicorn::Sdk::Simulator::Playgrounds
{
	class FpsSign :
		public Xr::Widgets::Features::Label
	{
		public:
			FpsSign(Viewers::SimulatorViewer *viewer);
	};
}

#endif
