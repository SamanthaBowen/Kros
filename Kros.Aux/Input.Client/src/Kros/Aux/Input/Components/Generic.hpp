#ifndef Kros_Aux_Input_Components_Generic_hpp
#define Kros_Aux_Input_Components_Generic_hpp

#include <optional>
#include <boost/qvm/vec.hpp>

#include "Kros/Aux/Input/Component.hpp"

#include "Generic/Actuations.hpp"
#include "Generic/Axises.hpp"

//! \brief %Generic Controller %Components.
namespace Kros::Aux::Input::Components::Generic
{
	// Variable Signals
	// TODO: template<template<?> Template, auto or placeholder Argument> Utils::template_apply.
	// TODO: extern InSignalComponent<StateTraits_ElementType_v<_1>> ValueChanged;

	// Device Parts
	extern Component<void> Trackpad;	//!< Analogous to OpenXR's "trackpad" subpath.
	extern Component<void> Trigger;		//!< Analogous to OpenXR's "trigger" subpath.
	extern Component<void> System;		//!< Analogous to OpenXR's "system" subpath.
	extern Component<void> Menu;		//!< Analogous to OpenXR's "menu" subpath.
}

#endif
