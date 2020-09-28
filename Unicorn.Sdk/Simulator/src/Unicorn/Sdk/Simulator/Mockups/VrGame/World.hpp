#ifndef Unicorn_Sdk_Simulator_Mockups_VrGame_World_hpp
#define Unicorn_Sdk_Simulator_Mockups_VrGame_World_hpp

#include <OgreEntity.h>
#include <OgreSceneManager.h>

namespace Unicorn::Sdk::Simulator::Mockups::VrGame
{
	class VrGameLayer;

	class World
	{
		friend VrGame::VrGameLayer;

		public:
			World();
		private:
			std::unique_ptr<Ogre::SceneManager> mScene;
			Ogre::Entity *mGround;
			Ogre::Entity *mSky;
			Ogre::Entity *mArena;
			Ogre::Entity *mArenaFence;
			Ogre::Entity *mCastle0;
			Ogre::Entity *mCastle1;
	};
}

#endif
