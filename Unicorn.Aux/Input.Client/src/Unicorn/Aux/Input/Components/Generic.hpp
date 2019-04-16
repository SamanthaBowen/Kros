#ifndef Unicorn_Aux_Input_Components_Generic_hpp
#define Unicorn_Aux_Input_Components_Generic_hpp

#include <optional>
#include <boost/qvm/vec.hpp>

#include "Unicorn/Aux/Input/Component.hpp"

namespace Unicorn::Aux::Input::Components::Generic
{
	extern Component<void> Trackpad;
	extern Component<void> Trigger;
	extern Component<void> System;
	extern Component<void> Menu;
	extern Component<void> Grip;

	extern Component<bool> Touch;
	extern Component<std::optional<boost::qvm::vec<double, 2>>> TouchTrack;
	extern Component<double> Press;
	extern Component<bool> Click;
}

#endif
