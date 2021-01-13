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
