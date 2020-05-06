#ifndef Unicorn_Sdk_Simulator_Actions_Misc_hpp
#define Unicorn_Sdk_Simulator_Actions_Misc_hpp

#include <Unicorn/Aux/Input/Action.hpp>

namespace Unicorn::Sdk::Simulator::Actions
{
	namespace File
	{
		extern Aux::Input::ActionSet ActionSet;

		extern Aux::Input::InSignalAction<void> Save;
		extern Aux::Input::InSignalAction<void> SaveAs;
	}

	namespace View
	{
		extern Aux::Input::ActionSet ActionSet;

		extern Aux::Input::InSignalAction<void> ResetZoom;
		extern Aux::Input::InSignalAction<void> ZoomIn;
		extern Aux::Input::InSignalAction<void> ZoomOut;
	}

	namespace Connect
	{
		extern Aux::Input::ActionSet ActionSet;

		extern Aux::Input::InSignalAction<void> ShareWith;
		extern Aux::Input::InSignalAction<void> Send;
	}
}

#endif
