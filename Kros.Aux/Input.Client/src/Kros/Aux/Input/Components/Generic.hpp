#ifndef Unicorn_Aux_Input_Components_Generic_hpp
#define Unicorn_Aux_Input_Components_Generic_hpp

#include <optional>
#include <boost/qvm/vec.hpp>

#include "Unicorn/Aux/Input/Component.hpp"

//! \brief %Generic Controller %Components.
namespace Unicorn::Aux::Input::Components::Generic
{
	// Variable Signals
	// TODO: template<template<?> Template, auto or placeholder Argument> Utils::template_apply.
	// TODO: extern InSignalComponent<StateTraits_ElementType_v<_1>> ValueChanged;

	// Device Parts
	extern Component<void> Trackpad;	//!< Analogous to OpenXR's "trackpad" subpath.
	extern Component<void> Trigger;		//!< Analogous to OpenXR's "trigger" subpath.
	extern Component<void> System;		//!< Analogous to OpenXR's "system" subpath.
	extern Component<void> Menu;		//!< Analogous to OpenXR's "menu" subpath.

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
