#ifndef Unicorn_Sdk_Simulator_Actions_Edit_hpp
#define Unicorn_Sdk_Simulator_Actions_Edit_hpp

#include <Unicorn/Aux/Input/Action.hpp>

namespace Unicorn::Sdk::Simulator::Actions::Edit
{
	extern Aux::Input::ActionSet ActionSet;

	namespace Clipboard
	{
		extern Aux::Input::InSignalAction<void> Cut;
		extern Aux::Input::InSignalAction<void> Copy;
		extern Aux::Input::InSignalAction<void> Paste;
	}
}

#endif
