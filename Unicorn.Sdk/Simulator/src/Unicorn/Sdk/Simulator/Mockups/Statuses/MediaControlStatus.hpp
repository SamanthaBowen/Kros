#ifndef Unicorn_Sdk_Simulator_Mockups_Statuses_MediaControlStatus_hpp
#define Unicorn_Sdk_Simulator_Mockups_Statuses_MediaControlStatus_hpp

#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>

#include "StatusSection.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Statuses
{
	//! \brief Status section for controlling media playback.
	class MediaControlStatus :
		public StatusSection
	{
		public:
			MediaControlStatus(Viewers::SimulatorViewer *viewer);
	};
}

#endif
