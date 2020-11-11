#ifndef Unicorn_Sdk_Simulator_Mockups_VrGame_World_hpp
#define Unicorn_Sdk_Simulator_Mockups_VrGame_World_hpp

#include <boost/units/systems/si/time.hpp>

#include <OgreEntity.h>
#include <OgreFrameListener.h>
#include <OgreSceneManager.h>

#include <btBulletCollisionCommon.h>

namespace Unicorn::Sdk::Simulator::Mockups::VrGame
{
	class VrGameLayer;
	class Sword;
	class Player;
	class Robot;

	//! \brief The logic of the mockup sword duel game.
	class World :
		private Ogre::FrameListener
	{
		friend VrGameLayer;
		friend Sword;
		friend Player;
		friend Robot;

		public:
			World();
			~World();

			Player *GetPlayer();
			Robot *GetRobot();
		private:
			std::unique_ptr<Ogre::SceneManager> mScene;
			std::unique_ptr<btCollisionConfiguration> mPhysicsConfiguration;
			std::unique_ptr<btDispatcher> mPhysicsDispatcher;
			std::unique_ptr<btBroadphaseInterface> mPhysicsBroadphaseInterface;
			std::unique_ptr<btCollisionWorld> mPhysicsWorld;
			Ogre::Entity *mGround;
			Ogre::Entity *mSky;
			Ogre::Entity *mArena;
			Ogre::Entity *mArenaFence;
			Ogre::Entity *mCastle0;
			Ogre::Entity *mCastle1;

			std::unique_ptr<Player> mPlayer;
			std::unique_ptr<Robot> mRobot;

			void Update(boost::units::quantity<boost::units::si::time> timeDelta);
			virtual bool frameStarted(const Ogre::FrameEvent& evt) override;
	};

	inline Player *World::GetPlayer()
	{
		return mPlayer.get();
	}

	inline Robot *World::GetRobot()
	{
		return mRobot.get();
	}
}

#include "Player.hpp"
#include "Robot.hpp"

#endif
