#ifndef Unicorn_Xr_Input_Actions_Text_hpp
#define Unicorn_Xr_Input_Actions_Text_hpp

#include <Unicorn/Aux/Input/Action.hpp>

#include "Unicorn/Xr/Input/CaretOperation.hpp"

namespace Unicorn::Xr::Input::Actions::Text
{
	extern Aux::Input::ActionSet ActionSet;

	/*!
		\brief Occurs when a primary text caret is created.
	*/
	extern Aux::Input::OutSignalAction<std::shared_ptr<const Widgets::TextCaret>> PrimaryCaretCreated;

	namespace Caret
	{
		/*!
			\brief Action taken to remove a caret from a field.
		*/
		extern Aux::Input::InSignalAction<CaretOperation<void>> Remove;

		/*!
			\brief Action taken to move a caret to the given text position.
		*/
		extern Aux::Input::InSignalAction<CaretOperation<Utils::Text::any_text_iterator>> Move;

		/*!
			\brief Action taken to insert the given text at a caret.
		*/
		extern Aux::Input::InSignalAction<CaretOperation<Utils::Text::any_text>> Insert;

		/*!
			\brief Action taken to erase the range of text from the caret's position to the given text position.
		*/
		extern Aux::Input::InSignalAction<CaretOperation<Utils::Text::any_text_iterator>> Erase;

		/*!
			\brief Action taken to start selecting text at the caret.
		*/
		extern Aux::Input::InSignalAction<CaretOperation<void>> StartSelection;

		/*!
			\brief Action taken to stop selecting text at the caret.
		*/
		extern Aux::Input::InSignalAction<CaretOperation<void>> StopSelection;
	}
}

#endif
