#ifndef Unicorn_Sdk_Simulator_Mockups_ActivityManagementWindow_hpp
#define Unicorn_Sdk_Simulator_Mockups_ActivityManagementWindow_hpp

#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>

#include "MinimalWindow.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
{
	class ActivityManagementWindow :
		public MinimalWindow
	{
		public:
			ActivityManagementWindow();
		private:
			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mWindowStubsContainer;
			std::unique_ptr<Xr::Widgets::Features::ProcedureButton> mCreateWindowButton;
	};
}

#endif
