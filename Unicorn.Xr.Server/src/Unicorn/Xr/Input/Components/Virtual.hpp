#ifndef Unicorn_Xr_Input_Components_Virtual_hpp
#define Unicorn_Xr_Input_Components_Virtual_hpp

#include <optional>

#include <Unicorn/Utils/Text/utf.hpp>
#include <Unicorn/Aux/Input/Component.hpp>

namespace Unicorn::Xr::Input::Components::Virtual
{
	namespace Keyboard
	{
		/*!
			\brief Addresses the label of the key on the VirtualKeyboard.
		*/
		extern Aux::Input::VariableComponent<std::optional<Utils::Text::utf8>> Label;

		// TODO: Move some of these to Aux.Input.
		/*!
			\brief Addresses the current level (e.g. unshifted, shifted) of the VirtualKeyboard.
		*/
		extern Aux::Input::VariableComponent<uint8_t> Level;

		/*!
			\brief Addresses the Num Lock status of the VirtualKeyboard.
		*/
		extern Aux::Input::VariableComponent<bool> NumLocked;

		/*!
			\brief Addresses the Caps Lock status of the VirtualKeyboard.
		*/
		extern Aux::Input::VariableComponent<bool> CapsLocked;
	}
}

#endif
