/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
