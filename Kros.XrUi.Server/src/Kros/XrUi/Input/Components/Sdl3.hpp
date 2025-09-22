#ifndef Kros_XrUi_Input_Components_Ois_hpp
#define Kros_XrUi_Input_Components_Ois_hpp

#include <boost/qvm/vec.hpp>
#include <Kros/Aux/Input/Component.hpp>

namespace Kros::XrUi::Input::Components::Sdl3
{
	namespace Keyboard
	{
		//! \brief Addresses whether SDL3 detects a text input repeat of a key.
		extern Aux::Input::InSignalComponent<void> Repeat;
	}

	namespace Mouse
	{
		extern Aux::Input::VariableComponent<const boost::qvm::vec<double, 2>> PointerPositionInWindowSpace;
	}
}

#endif
