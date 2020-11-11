#ifndef Unicorn_Sdk_Simulator_Actions_Edit_hpp
#define Unicorn_Sdk_Simulator_Actions_Edit_hpp

#include <Unicorn/Aux/Input/Action.hpp>

namespace Unicorn::Sdk::Simulator::Actions::Edit
{
	//! \brief Actions available when editing a resource or data.
	extern Aux::Input::ActionSet ActionSet;

	namespace Clipboard
	{
		extern Aux::Input::InSignalAction<void> Cut;	//!< Action taken to delete and copy the selected content.
		extern Aux::Input::InSignalAction<void> Copy;	//!< Action taken to copy the selected content.
		extern Aux::Input::InSignalAction<void> Paste;	//!< Action taken to place the copied content at the selected position.
	}
}

#endif
