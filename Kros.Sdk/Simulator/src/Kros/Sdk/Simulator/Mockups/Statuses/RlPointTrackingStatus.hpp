#ifndef Kros_Sdk_Simulator_Mockups_Statuses_RlPointTrackingStatus_hpp
#define Kros_Sdk_Simulator_Mockups_Statuses_RlPointTrackingStatus_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>

#include "StatusSection.hpp"

namespace Kros::Sdk::Simulator::Viewers
{
	class SimulatorViewer;
}

namespace Kros::Sdk::Simulator::Mockups
{
	class RlPointTrackingService;
}

namespace Kros::Sdk::Simulator::Mockups::Statuses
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
