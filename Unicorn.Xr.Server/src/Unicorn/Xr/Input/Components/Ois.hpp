#ifndef Unicorn_Xr_Input_Components_Ois_hpp
#define Unicorn_Xr_Input_Components_Ois_hpp

#include <Unicorn/Aux/Input/Component.hpp>

namespace Unicorn::Xr::Input::Components::Ois
{
	namespace Keyboard
	{
		/*!
			\brief Addresses whether OIS detects a text input repeat of a key.
		*/
		extern Aux::Input::InSignalComponent<void> Repeat;

		/*!
			\brief Addresses the text OIS associates with the key.
		*/
		extern Aux::Input::VariableComponent<const char32_t> Text;
	}
}

#endif
