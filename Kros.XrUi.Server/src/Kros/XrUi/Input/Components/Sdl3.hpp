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

#ifndef Kros_XrUi_Input_Components_Ois_hpp
#define Kros_XrUi_Input_Components_Ois_hpp

#include <boost/qvm/vec.hpp>
#include <Kros/Aux/Input/Component.hpp>

namespace Kros::XrUi::Input::Components::Sdl3
{
	namespace Keyboard
	{
		//! \brief Addresses whether SDL3 detects a text input repeat of a key.
		extern Aux::Input::InSignalComponent<void> Repeat;
	}

	namespace Mouse
	{
		extern Aux::Input::VariableComponent<const boost::qvm::vec<double, 2>> PointerPositionInWindowSpace;
	}
}

#endif
