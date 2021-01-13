#ifndef Kros_Sdk_Simulator_Mockups_Statuses_FramerateStatus_hpp
#define Kros_Sdk_Simulator_Mockups_Statuses_FramerateStatus_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>
#include <Kros/XrUi/Widgets/Containers/Grid2dContainer.hpp>

#include "StatusSection.hpp"

namespace Kros::Sdk::Simulator::Viewers
{
	class SimulatorViewer;
}

namespace Kros::Sdk::Simulator::Mockups::Statuses
{
	//! \brief Status section for displaying framerate metrics.
	class FramerateStatus :
		public StatusSection
	{
		public:
			FramerateStatus(Viewers::SimulatorViewer *viewer);
		private:
			std::unique_ptr<XrUi::Widgets::Containers::Grid2dContainer> mGrid;
	};
}

#endif
