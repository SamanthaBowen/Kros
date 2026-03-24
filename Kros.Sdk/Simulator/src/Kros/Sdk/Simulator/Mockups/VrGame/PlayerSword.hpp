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

#ifndef Kros_Sdk_Simulator_Mockups_VrGame_PlayerSword_hpp
#define Kros_Sdk_Simulator_Mockups_VrGame_PlayerSword_hpp

#include "Sword.hpp"

namespace Kros::Sdk::Simulator::Mockups::VrGame
{
	class Player;

	//! \brief Represents the player's virtual sword.
	class PlayerSword :
		public Sword
	{
		friend Player;

		private:
			PlayerSword(World *world);
	};
}

#endif
