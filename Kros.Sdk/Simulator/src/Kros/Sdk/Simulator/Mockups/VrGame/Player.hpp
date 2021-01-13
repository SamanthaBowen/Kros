#ifndef Kros_Sdk_Simulator_Mockups_VrGame_Player_hpp
#define Kros_Sdk_Simulator_Mockups_VrGame_Player_hpp

#include <boost/units/systems/si/time.hpp>

#include <Kros/Utils/Geometry/Pose.hpp>
#include <Kros/Aux/Graphics/Colors/Color.hpp>

#include <btBulletCollisionCommon.h>

#include "PlayerSword.hpp"

namespace Kros::Sdk::Simulator::Mockups::VrGame
{
	class World;

	//! \brief Represents the player user in the mockup game.
	class Player
	{
		friend World;

		public:
			~Player();

			Utils::Geometry::Pose GetPose() const;
			void SetPose(const Utils::Geometry::Pose &pose);

			btCollisionObject *GetPhysicsObject();

			PlayerSword *GetSword();
		private:
			World *mWorld;
			std::unique_ptr<PlayerSword> mSword;
			std::unique_ptr<btCollisionShape> mPhysicsShape;
			std::unique_ptr<btCollisionObject> mPhysicsObject;

			Player(World *world);
	};

	inline btCollisionObject *Player::GetPhysicsObject()
	{
		return mPhysicsObject.get();
	}

	inline PlayerSword *Player::GetSword()
	{
		return mSword.get();
	}
}

#endif
