#ifndef Unicorn_Sdk_Simulator_Mockups_VrGame_Sword_hpp
#define Unicorn_Sdk_Simulator_Mockups_VrGame_Sword_hpp

#include <Unicorn/Utils/Geometry/Pose.hpp>

#include <OgreEntity.h>
#include <OgreSubEntity.h>
#include <OgreSceneNode.h>

namespace Unicorn::Sdk::Simulator::Mockups::VrGame
{
	class World;

	class Sword
	{
		friend World;

		public:
			~Sword();

			Utils::Geometry::Pose GetPose() const;
			void SetPose(const Utils::Geometry::Pose &pose);
		protected:
			World *mWorld;
			Ogre::SceneNode *mNode;
			Ogre::Entity *mEntity;
			Ogre::SubEntity *mHandle;
			Ogre::SubEntity *mBlade;

			Sword(World *world, const char *meshName);
	};
}

#endif
