#ifndef Unicorn_Sdk_Simulator_Actions_Misc_hpp
#define Unicorn_Sdk_Simulator_Actions_Misc_hpp

#include <Unicorn/Aux/Input/Action.hpp>

namespace Unicorn::Sdk::Simulator::Actions
{
	//! \brief %File %Actions.
	namespace File
	{
		//! \brief Actions available when working with a file resource.
		extern Aux::Input::ActionSet ActionSet;

		extern Aux::Input::InSignalAction<void> Save;	//!< Action taken to save the changed resource at the original resource.
		extern Aux::Input::InSignalAction<void> SaveAs;	//!< Action taken to save the changed resource at a resource to be specified later.
	}

	//! \brief %View %Actions.
	namespace View
	{
		//! \brief Actions available when viewing a resource or data.
		extern Aux::Input::ActionSet ActionSet;

		extern Aux::Input::InSignalAction<void> ResetZoom;
		extern Aux::Input::InSignalAction<void> ZoomIn;
		extern Aux::Input::InSignalAction<void> ZoomOut;
	}

	//! \brief %Connect %Actions.
	namespace Connect
	{
		//! \brief Actions available when working with a communications resource or a sharable resource.
		extern Aux::Input::ActionSet ActionSet;

		extern Aux::Input::InSignalAction<void> ShareWith;
		extern Aux::Input::InSignalAction<void> Send;
	}
}

#endif
