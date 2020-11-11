#ifndef Unicorn_Sdk_Simulator_Mockups_Statuses_RlPointTrackingStatus_hpp
#define Unicorn_Sdk_Simulator_Mockups_Statuses_RlPointTrackingStatus_hpp

#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

#include "StatusSection.hpp"

namespace Unicorn::Sdk::Simulator::Viewers
{
	class SimulatorViewer;
}

namespace Unicorn::Sdk::Simulator::Mockups
{
	class RlPointTrackingService;
}

namespace Unicorn::Sdk::Simulator::Mockups::Statuses
{
	//! \brief Status section for controlling RlPointTrackingService.
	class RlPointTrackingStatus :
		public StatusSection
	{
		public:
			RlPointTrackingStatus(Viewers::SimulatorViewer *viewer);
			~RlPointTrackingStatus();
		private:
			std::shared_ptr<RlPointTrackingService> mService;
	};
}

#endif
