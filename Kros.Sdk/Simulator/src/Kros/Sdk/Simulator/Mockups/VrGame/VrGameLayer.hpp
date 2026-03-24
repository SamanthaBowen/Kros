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

#ifndef Kros_Sdk_Simulator_Mockups_VrGame_VrGameLayer_hpp
#define Kros_Sdk_Simulator_Mockups_VrGame_VrGameLayer_hpp

#include <Kros/XrUi/Layers/OgreVrLayer.hpp>

#include "World.hpp"

namespace Kros::Sdk::Simulator::Mockups::VrGame
{
	//! \brief A Layer where the mockup sword duel game environment is.
	class VrGameLayer :
		public XrUi::Layers::OgreVrLayer
	{
		public:
			VrGameLayer(std::shared_ptr<World> world);
		private:
			std::shared_ptr<World> mWorld;
	};
}

#endif
