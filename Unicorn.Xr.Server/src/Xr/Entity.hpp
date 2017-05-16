#ifndef Unicorn_Xr_Entity_hpp
#define Unicorn_Xr_Entity_hpp

#include <memory>
#include <string>
#include <unordered_set>

#include "OgreSceneNode.h"

#include "Pose.hpp"

namespace Unicorn
{
namespace Xr
{
	class Entity :
		public std::enable_shared_from_this<Entity>
	{
		friend class Root;

		public:
			// TODO: Events, or whatever.
			// TODO: BoundingBoxes

			Entity();
			Entity(const std::string &name);

			virtual ~Entity();

			// TODO: Fix this weirdness.
			Entity *GetParent() const;
			const std::unordered_set<std::shared_ptr<Entity>> &GetChildren() const;
			const std::string &GetName() const;
			const Pose &GetPose() const;

			void SetParent(Entity *parent);

			bool AddChild(std::shared_ptr<Entity> child);
			bool RemoveChild(std::shared_ptr<Entity> child);

			void SetName(const std::string &name);
			void SetPose(const Pose &pose);
		protected:
			Ogre::SceneNode *GetSceneNode();
			virtual void UpdateSceneNode();
		private:
			Entity *mParent;
			std::unordered_set<std::shared_ptr<Entity>> mChildren;
			std::string mName;
			Pose mPose;

			Ogre::SceneNode *mSceneNode;

			Ogre::SceneManager *GetSceneManager();
			void UpdateSceneNodes();
	};
}
}

#endif
