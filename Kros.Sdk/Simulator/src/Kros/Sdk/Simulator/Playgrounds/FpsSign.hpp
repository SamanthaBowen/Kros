#ifndef Kros_Sdk_Simulator_Playgrounds_FpsSign_hpp
#define Kros_Sdk_Simulator_Playgrounds_FpsSign_hpp

#include <Kros/XrUi/Widgets/Features/Label.hpp>

#include "Kros/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

namespace Kros::Sdk::Simulator::Playgrounds
{
	class FpsSign :
		public XrUi::Widgets::Features::Label
	{
		public:
			FpsSign(Viewers::SimulatorViewer *viewer);
	};
}

#endif
