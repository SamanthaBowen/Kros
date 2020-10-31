#ifndef Unicorn_Sdk_Simulator_Mockups_StatusWindow_hpp
#define Unicorn_Sdk_Simulator_Mockups_StatusWindow_hpp

#include "MinimalWindow.hpp"
#include "Statuses/ClockStatus.hpp"
#include "Statuses/FramerateStatus.hpp"
#include "Statuses/RlPointTrackingStatus.hpp"

namespace Unicorn::Sdk::Simulator::Viewers
{
	class SimulatorViewer;
}

namespace Unicorn::Sdk::Simulator::Mockups
{
	class StatusWindow :
		public MinimalWindow
	{
		public:
			StatusWindow(Viewers::SimulatorViewer *viewer);
		private:
			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mStatusesContainer;
			std::unique_ptr<Statuses::ClockStatus> mClock;
			std::unique_ptr<Statuses::FramerateStatus> mFramerate;
			std::unique_ptr<Statuses::RlPointTrackingStatus> mRlTrackingStatus;
	};
}

#endif
