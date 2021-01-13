#ifndef Kros_XrUi_Input_Components_Ois_hpp
#define Kros_XrUi_Input_Components_Ois_hpp

#include <Kros/Aux/Input/Component.hpp>

namespace Kros::XrUi::Input::Components::Ois
{
	namespace Keyboard
	{
		//! \brief Addresses whether OIS detects a text input repeat of a key.
		extern Aux::Input::InSignalComponent<void> Repeat;

		//! \brief Addresses the text OIS associates with the key.
		extern Aux::Input::VariableComponent<const char32_t> Text;
	}
}

#endif
