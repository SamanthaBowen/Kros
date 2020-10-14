#ifndef Unicorn_Sdk_Simulator_Mockups_VrGame_World_hpp
#define Unicorn_Sdk_Simulator_Mockups_VrGame_World_hpp

#include <boost/units/systems/si/time.hpp>

#include <OgreEntity.h>
#include <OgreFrameListener.h>
#include <OgreSceneManager.h>

namespace Unicorn::Sdk::Simulator::Mockups::VrGame
{
	class VrGameLayer;
	class Sword;
	class PlayerSword;
	class Robot;

	class World :
		private Ogre::FrameListener
	{
		friend VrGameLayer;
		friend Sword;
		friend Robot;

		public:
			World();
			~World();

			PlayerSword *GetPlayerSword();
			Robot *GetRobot();
		private:
			std::unique_ptr<Ogre::SceneManager> mScene;
			Ogre::Entity *mGround;
			Ogre::Entity *mSky;
			Ogre::Entity *mArena;
			Ogre::Entity *mArenaFence;
			Ogre::Entity *mCastle0;
			Ogre::Entity *mCastle1;

			std::unique_ptr<PlayerSword> mPlayerSword;
			std::unique_ptr<Robot> mRobot;

			void Update(boost::units::quantity<boost::units::si::time> timeDelta);
			virtual bool frameStarted(const Ogre::FrameEvent& evt) override;
	};

	inline PlayerSword *World::GetPlayerSword()
	{
		return mPlayerSword.get();
	}

	inline Robot *World::GetRobot()
	{
		return mRobot.get();
	}
}

#include "PlayerSword.hpp"
#include "Robot.hpp"

#endif
