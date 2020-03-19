#ifndef Unicorn_Sdk_Simulator_Mockups_StatusWindow_hpp
#define Unicorn_Sdk_Simulator_Mockups_StatusWindow_hpp

#include "MinimalWindow.hpp"
#include "Statuses/ClockStatus.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
{
	class StatusWindow :
		public MinimalWindow
	{
		public:
			StatusWindow();
		private:
			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mStatusesContainer;
			std::unique_ptr<Statuses::ClockStatus> mClock;
	};
}

#endif
