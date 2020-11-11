#ifndef Unicorn_Sdk_Simulator_Mockups_Statuses_FramerateStatus_hpp
#define Unicorn_Sdk_Simulator_Mockups_Statuses_FramerateStatus_hpp

#include <Unicorn/Aux/Graphics/Colors/Color.hpp>
#include <Unicorn/Xr/Widgets/Containers/Grid2dContainer.hpp>

#include "StatusSection.hpp"

namespace Unicorn::Sdk::Simulator::Viewers
{
	class SimulatorViewer;
}

namespace Unicorn::Sdk::Simulator::Mockups::Statuses
{
	//! \brief Status section for displaying framerate metrics.
	class FramerateStatus :
		public StatusSection
	{
		public:
			FramerateStatus(Viewers::SimulatorViewer *viewer);
		private:
			std::unique_ptr<Xr::Widgets::Containers::Grid2dContainer> mGrid;
	};
}

#endif
