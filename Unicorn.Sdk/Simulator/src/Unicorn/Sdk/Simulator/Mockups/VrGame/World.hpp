#ifndef Unicorn_Sdk_Simulator_Mockups_VrGame_World_hpp
#define Unicorn_Sdk_Simulator_Mockups_VrGame_World_hpp

#include <OgreEntity.h>
#include <OgreSceneManager.h>

namespace Unicorn::Sdk::Simulator::Mockups::VrGame
{
	class Sword;
	class PlayerSword;
	class VrGameLayer;

	class World
	{
		friend VrGameLayer;
		friend Sword;
		friend PlayerSword;

		public:
			World();
			~World();

			PlayerSword *GetPlayerSword();
		private:
			std::unique_ptr<Ogre::SceneManager> mScene;
			Ogre::Entity *mGround;
			Ogre::Entity *mSky;
			Ogre::Entity *mArena;
			Ogre::Entity *mArenaFence;
			Ogre::Entity *mCastle0;
			Ogre::Entity *mCastle1;

			std::unique_ptr<PlayerSword> mPlayerSword;
	};

	inline PlayerSword *World::GetPlayerSword()
	{
		return mPlayerSword.get();
	}
}

#include "PlayerSword.hpp"

#endif
