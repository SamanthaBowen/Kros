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

#ifndef Kros_Sdk_Simulator_Playgrounds_Playground_hpp
#define Kros_Sdk_Simulator_Playgrounds_Playground_hpp

#include <Kros/XrUi/MovableEntity.hpp>
#include <Kros/XrUi/Geolocation/Earth.hpp>

#include "Kros/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

namespace Kros::Sdk::Simulator
{
	namespace Playgrounds
	{
		class Playground :
			public XrUi::MovableEntity
		{
			public:
				Playground(XrUi::Geolocation::Earth *earth, Viewers::SimulatorViewer *viewer);
		};
	}
}

#endif
