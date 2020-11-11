#ifndef Unicorn_Sdk_Simulator_Mockups_Statuses_ClockStatus_hpp
#define Unicorn_Sdk_Simulator_Mockups_Statuses_ClockStatus_hpp

#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>

#include "StatusSection.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Statuses
{
	//! \brief Status section for displaying date and time.
	class ClockStatus :
		public StatusSection
	{
		public:
			ClockStatus();
		private:
			std::shared_ptr<Xr::Sources::Source<std::chrono::system_clock::time_point>> mDatetimeSource;

			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mContainer;
			std::unique_ptr<Xr::Widgets::Features::Label> mTimeofdayLabel;
			std::unique_ptr<Xr::Widgets::Features::Label> mDateLabel;

			boost::signals2::scoped_connection mDatetimeChangedConnection;
	};
}

#endif
