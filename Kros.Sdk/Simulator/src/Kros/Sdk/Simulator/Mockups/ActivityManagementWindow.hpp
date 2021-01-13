#ifndef Kros_Sdk_Simulator_Mockups_ActivityManagementWindow_hpp
#define Kros_Sdk_Simulator_Mockups_ActivityManagementWindow_hpp

#include <unordered_map>
#include <Kros/XrUi/Widgets/Features/ProcedureButton.hpp>

#include "MinimalWindow.hpp"

namespace Kros::Sdk::Simulator::Mockups
{
	class ActivityWindow;
	class ActivityWindowStub;
	class Station;
	
	//! \brief The Window that serves a similar role as the traditional desktop's "taskbar".
	class ActivityManagementWindow :
		public MinimalWindow
	{
		friend Station;

		public:
			ActivityManagementWindow(Station *station);
		private:
			Station *mStation;
			std::unique_ptr<XrUi::Widgets::Containers::LinearContainer> mWindowStubsContainer;
			std::unique_ptr<XrUi::Widgets::Features::ProcedureButton> mCreateWindowButton;

			std::unordered_map<ActivityWindow*, ActivityWindowStub*> mWindowStubsByWindow;

			void AddActivityWindow(ActivityWindow *window);
			void RemoveActivityWindow(ActivityWindow *window);
	};
}

#endif
