#ifndef Unicorn_Aux_Input_Components_Generic_hpp
#define Unicorn_Aux_Input_Components_Generic_hpp

#include <optional>
#include <boost/qvm/vec.hpp>

#include "Unicorn/Aux/Input/Component.hpp"

namespace Unicorn::Aux::Input::Components::Generic
{
	// Variable Signals
	// TODO: template<template<?> Template, auto or placeholder Argument> Utils::template_apply.
	// TODO: extern InSignalComponent<StateTraits_ElementType_v<_1>> ValueChanged;

	// Device Parts
	extern Component<void> Trackpad;
	extern Component<void> Trigger;
	extern Component<void> System;
	extern Component<void> Menu;
	extern Component<void> Grip;

	// Device Part Variable
	extern VariableComponent<const bool> Touch;
	extern VariableComponent<const std::optional<boost::qvm::vec<double, 2>>> TouchTrack;
	extern VariableComponent<const double> Press;
	extern VariableComponent<const bool> Click;
}

#endif
