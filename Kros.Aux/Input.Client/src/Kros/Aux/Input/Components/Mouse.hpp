#ifndef Kros_Xr_Input_Components_Mouse_hpp
#define Kros_Xr_Input_Components_Mouse_hpp

#include <boost/qvm/vec.hpp>

#include "Kros/Aux/Input/Component.hpp"

//! \brief %Keyboard %Components.
namespace Kros::Aux::Input::Components::Mouse
{
	extern InSignalComponent<boost::qvm::vec<double, 2>> Pointer;
	extern Component<void> PrimaryButton;
	extern Component<void> SecondaryButton;
	extern Component<void> TertiaryButton;
	extern Component<void> BackButton;
	extern Component<void> ForwardButton;
	extern InSignalComponent<double> ScrollWheelVertical;
	extern VariableComponent<const double> ScrollWheelHorizontal;
}

#endif
