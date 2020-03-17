#ifndef Unicorn_Sdk_Simulator_Mockups_StatusWindow_hpp
#define Unicorn_Sdk_Simulator_Mockups_StatusWindow_hpp

#include <chrono>
#include <Unicorn/Xr/Sources/Source.hpp>

#include "MinimalWindow.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
{
	class StatusWindow :
		public MinimalWindow
	{
		public:
			StatusWindow();
		private:
			std::shared_ptr<Xr::Sources::Source<std::chrono::system_clock::time_point>> mDatetimeSource;

			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mStatusesContainer;
			std::unique_ptr<Xr::Widgets::Features::Label> mTimeofdayLabel;
			std::unique_ptr<Xr::Widgets::Features::Label> mDateLabel;

			boost::signals2::scoped_connection mDatetimeChangedConnection;
	};
}

#endif
