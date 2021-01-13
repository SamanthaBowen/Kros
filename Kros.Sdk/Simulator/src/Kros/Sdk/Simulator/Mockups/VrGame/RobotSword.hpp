#ifndef Kros_Sdk_Simulator_Mockups_VrGame_RobotSword_hpp
#define Kros_Sdk_Simulator_Mockups_VrGame_RobotSword_hpp

#include "Sword.hpp"

namespace Kros::Sdk::Simulator::Mockups::VrGame
{
	class Robot;

	//! \brief Represents the robot's sword.
	class RobotSword :
		public Sword
	{
		friend Robot;

		private:
			RobotSword(World *world);
	};
}

#endif
