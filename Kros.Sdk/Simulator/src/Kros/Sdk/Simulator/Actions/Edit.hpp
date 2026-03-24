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

#ifndef Kros_Sdk_Simulator_Actions_Edit_hpp
#define Kros_Sdk_Simulator_Actions_Edit_hpp

#include <Kros/Aux/Input/Action.hpp>

//! \brief %Edit %Actions.
namespace Kros::Sdk::Simulator::Actions::Edit
{
	//! \brief Actions available when editing a resource or data.
	extern Aux::Input::ActionSet ActionSet;

	//! \brief %Clipboard %Actions.
	namespace Clipboard
	{
		extern Aux::Input::InSignalAction<void> Cut;	//!< Action taken to delete and copy the selected content.
		extern Aux::Input::InSignalAction<void> Copy;	//!< Action taken to copy the selected content.
		extern Aux::Input::InSignalAction<void> Paste;	//!< Action taken to place the copied content at the selected position.
	}
}

#endif
