#ifndef Unicorn_Xr_Input_Components_Generic_hpp
#define Unicorn_Xr_Input_Components_Generic_hpp

#include <optional>
#include <boost/qvm/vec.hpp>

#include "Unicorn/Aux/Input/Component.hpp"

namespace Unicorn::Xr::Input::Components::Generic
{
	extern Component Trackpad;
	extern Component Trigger;
	extern Component System;
	extern Component Menu;
	extern Component Grip;

	extern Component<bool> Touch;
	extern Component<std::optional<boost::qvm::vec<double, 2>>> TouchTrack;
	extern Component<double> Press;
	extern Component<bool> Click;
}

#endif
