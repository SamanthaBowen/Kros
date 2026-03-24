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

#ifndef Kros_XrUi_Input_Components_Virtual_hpp
#define Kros_XrUi_Input_Components_Virtual_hpp

#include <optional>

#include <Kros/Utils/Text/utf.hpp>
#include <Kros/Aux/Input/Component.hpp>

namespace Kros::XrUi::Input::Components::Virtual
{
	namespace Keyboard
	{
		//! \brief Addresses the label of the key on the VirtualKeyboard.
		extern Aux::Input::VariableComponent<std::optional<Utils::Text::utf8>> Label;

		// TODO: Move some of these to Aux.Input.
		//! \brief Addresses the current level (e.g. unshifted, shifted) of the VirtualKeyboard.
		extern Aux::Input::VariableComponent<uint8_t> Level;

		//! \brief Addresses the Num Lock status of the VirtualKeyboard.
		extern Aux::Input::VariableComponent<bool> NumLocked;

		//! \brief Addresses the Caps Lock status of the VirtualKeyboard.
		extern Aux::Input::VariableComponent<bool> CapsLocked;
	}
}

#endif
