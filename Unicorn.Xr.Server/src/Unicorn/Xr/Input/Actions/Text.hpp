#ifndef Unicorn_Xr_Input_Actions_Text_hpp
#define Unicorn_Xr_Input_Actions_Text_hpp

#include <Unicorn/Aux/Input/Action.hpp>

#include "Unicorn/Xr/Input/CaretOperation.hpp"

namespace Unicorn::Xr::Input::Actions::Text
{
	extern Aux::Input::ActionSet ActionSet;

	extern Aux::Input::OutSignalAction<std::shared_ptr<const Widgets::TextCaret>> PrimaryCaretCreated;

	namespace Caret
	{
		extern Aux::Input::InSignalAction<CaretOperation<void>> Remove;
		extern Aux::Input::InSignalAction<CaretOperation<Utils::Text::any_text_iterator>> Move;
		extern Aux::Input::InSignalAction<CaretOperation<Utils::Text::any_text>> Insert;
		extern Aux::Input::InSignalAction<CaretOperation<Utils::Text::any_text_iterator>> Erase;
		extern Aux::Input::InSignalAction<CaretOperation<void>> StartSelection;
		extern Aux::Input::InSignalAction<CaretOperation<void>> StopSelection;
	}
}

#endif
