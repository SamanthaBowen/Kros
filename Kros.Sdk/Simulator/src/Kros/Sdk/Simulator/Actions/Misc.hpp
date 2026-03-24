/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Sdk_Simulator_Actions_Misc_hpp
#define Kros_Sdk_Simulator_Actions_Misc_hpp

#include <Kros/Aux/Input/Action.hpp>

namespace Kros::Sdk::Simulator::Actions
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
