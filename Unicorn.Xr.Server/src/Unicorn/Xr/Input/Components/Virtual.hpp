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
	}
}

#endif
