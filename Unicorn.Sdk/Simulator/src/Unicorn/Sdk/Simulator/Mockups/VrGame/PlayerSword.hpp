#ifndef Unicorn_Sdk_Simulator_Mockups_VrGame_PlayerSword_hpp
#define Unicorn_Sdk_Simulator_Mockups_VrGame_PlayerSword_hpp

#include "Sword.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::VrGame
{
	class PlayerSword :
		public Sword
	{
		friend World;

		private:
			PlayerSword(World *world);
	};
}

#endif
