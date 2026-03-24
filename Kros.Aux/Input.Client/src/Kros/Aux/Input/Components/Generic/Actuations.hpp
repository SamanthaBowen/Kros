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

#ifndef Kros_Aux_Input_Components_Generic_Actuations_hpp
#define Kros_Aux_Input_Components_Generic_Actuations_hpp

#include <optional>
#include <boost/qvm/vec.hpp>

#include "Kros/Aux/Input/Component.hpp"

//! \brief %Generic Controller %Components.
namespace Kros::Aux::Input::Components::Generic
{
	// TODO: Grip or "squeeze"?
	extern Component<void> Grip;

	// Device Part Variable
	extern VariableComponent<const bool> Touch;	//!< Analogous to OpenXR's "touch" subpath.

	/*!
		\brief Addresses where on a touch sensor the touch is occuring.

		Analogous to OpenXR's "x" and "y" for Trackpad.
	*/
	extern VariableComponent<const std::optional<boost::qvm::vec<double, 2>>> TouchTrack;

	/*!
		\brief Addresses the pressure on a pressure or touch sensor.

		Analogous to OpenXR's "value" for Trigger.
	*/
	extern VariableComponent<const double> Press;

	extern VariableComponent<const bool> Click;	//!< Similar to OpenXR's "click" subpath.
}

#endif
