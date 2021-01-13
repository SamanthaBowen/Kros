#ifndef Unicorn_Sdk_Simulator_Mockups_StatusWindow_hpp
#define Unicorn_Sdk_Simulator_Mockups_StatusWindow_hpp

#include "MinimalWindow.hpp"
#include "Statuses/ClockStatus.hpp"
#include "Statuses/MediaControlStatus.hpp"
#include "Statuses/FramerateStatus.hpp"

namespace Unicorn::Sdk::Simulator::Viewers
{
	class SimulatorViewer;
}

namespace Unicorn::Sdk::Simulator::Mockups
{
	//! \brief The Window that serves a similar role as the traditional desktop's "notification bar" or status bar.
	class StatusWindow :
		public MinimalWindow
	{
		public:
			StatusWindow(Viewers::SimulatorViewer *viewer);
		private:
			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mStatusesContainer;
			std::unique_ptr<Statuses::ClockStatus> mClock;
			std::unique_ptr<Statuses::MediaControlStatus> mMediaControl;
			std::unique_ptr<Statuses::FramerateStatus> mFramerate;
	};
}

#endif
