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

#ifndef Kros_XrUi_Input_Actions_Text_hpp
#define Kros_XrUi_Input_Actions_Text_hpp

#include <Kros/Aux/Input/Action.hpp>

#include "Kros/XrUi/Input/CaretOperation.hpp"

namespace Kros::XrUi::Input::Actions::Text
{
	extern Aux::Input::ActionSet ActionSet;

	//! \brief Occurs when a primary text caret is created.
	extern Aux::Input::OutSignalAction<std::shared_ptr<const TextCaret>> PrimaryCaretCreated;

	namespace Caret
	{
		//! \brief Action taken to remove a caret from a field.
		extern Aux::Input::InSignalAction<CaretOperation<void>> Remove;

		//! \brief Action taken to move a caret to the given text position.
		extern Aux::Input::InSignalAction<CaretOperation<Utils::Text::any_text_iterator>> Move;

		//! \brief Action taken to insert the given text at a caret.
		extern Aux::Input::InSignalAction<CaretOperation<Utils::Text::any_text>> Insert;

		//! \brief Action taken to erase the range of text from the caret's position to the given text position.
		extern Aux::Input::InSignalAction<CaretOperation<Utils::Text::any_text_iterator>> Erase;

		//! \brief Action taken to start selecting text at the caret.
		extern Aux::Input::InSignalAction<CaretOperation<void>> StartSelection;

		//! \brief Action taken to stop selecting text at the caret.
		extern Aux::Input::InSignalAction<CaretOperation<void>> StopSelection;
	}
}

#endif
