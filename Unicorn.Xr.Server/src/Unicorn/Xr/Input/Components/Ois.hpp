#ifndef Unicorn_Xr_Input_Components_Ois_hpp
#define Unicorn_Xr_Input_Components_Ois_hpp

#include <Unicorn/Aux/Input/Component.hpp>

namespace Unicorn::Xr::Input::Components::Ois
{
	namespace Keyboard
	{
		extern Aux::Input::InSignalComponent<void> Repeat;
		extern Aux::Input::VariableComponent<const char32_t> Text;
	}
}

#endif
