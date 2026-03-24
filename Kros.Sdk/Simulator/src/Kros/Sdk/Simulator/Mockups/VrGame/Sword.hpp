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

#ifndef Kros_Sdk_Simulator_Mockups_VrGame_Sword_hpp
#define Kros_Sdk_Simulator_Mockups_VrGame_Sword_hpp

#include <Kros/Utils/Geometry/Pose.hpp>

#include <OgreEntity.h>
#include <OgreSubEntity.h>
#include <OgreSceneNode.h>

#include <btBulletCollisionCommon.h>

namespace Kros::Sdk::Simulator::Mockups::VrGame
{
	class World;

	//! \brief Represents a movable sword.
	class Sword
	{
		friend World;

		public:
			~Sword();

			Utils::Geometry::Pose GetPose() const;
			void SetPose(const Utils::Geometry::Pose &pose);

			btCollisionObject *GetPhysicsObject();
		protected:
			World *mWorld;
			Ogre::SceneNode *mNode;
			Ogre::Entity *mEntity;
			Ogre::SubEntity *mHandle;
			Ogre::SubEntity *mBlade;
			std::unique_ptr<btCollisionShape> mPhysicsShape;
			std::unique_ptr<btCollisionObject> mPhysicsObject;

			Utils::Geometry::Pose mPose;
			Utils::Geometry::Pose mCollisionOffset;

			Sword(World *world, const char *meshName);

			void UpdatePhysicsObjectPose();
	};

	inline btCollisionObject *Sword::GetPhysicsObject()
	{
		return mPhysicsObject.get();
	}
}

#endif
