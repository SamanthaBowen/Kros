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

#ifndef Kros_XrUi_Input_Components_Skeleton_hpp
#define Kros_XrUi_Input_Components_Skeleton_hpp

#include <optional>
#include <Kros/Aux/Input/Component.hpp>

#include "Kros/XrUi/Geometry/Quantities.hpp"
#include "Kros/XrUi/Geometry/Space.hpp"

namespace Kros::XrUi::Input::Components::Skeleton
{
	namespace HandSurface
	{
		extern Aux::Input::Component<Geometry::Space> Center;
	}

	namespace Site
	{
		extern Aux::Input::Component<Geometry::Space> Space;
	}

	namespace Joint
	{
		using Site::Space;

		extern Aux::Input::VariableComponent<const boost::qvm::quat<double>> Bend;
	}

	namespace Bone
	{
		extern Aux::Input::Component<Geometry::Space> Midpoint;
		extern Aux::Input::VariableComponent<const Geometry::Length> Length;
	}
}

#endif
