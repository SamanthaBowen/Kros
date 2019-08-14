#ifndef Unicorn_Xr_Input_Components_Virtual_hpp
#define Unicorn_Xr_Input_Components_Virtual_hpp

#include <optional>

#include <Unicorn/Utils/Text/utf.hpp>
#include <Unicorn/Aux/Input/Component.hpp>

namespace Unicorn::Xr::Input::Components::Virtual
{
	namespace Keyboard
	{
		extern Aux::Input::VariableComponent<std::optional<Utils::Text::utf8>> Label;

		// TODO: Move some of these to Aux.Input.
		extern Aux::Input::VariableComponent<uint8_t> Level;
		extern Aux::Input::VariableComponent<bool> NumLocked;
		extern Aux::Input::VariableComponent<bool> CapsLocked;
	}
}

#endif
