#ifndef Unicorn_Xr_Entity_hpp
#define Unicorn_Xr_Entity_hpp

#include <memory>
#include <string>
#include <unordered_set>

#include <boost/signals2/signal.hpp>
#include <Utils/auto_shared.hpp>
#include "OgreSceneNode.h"

#include "Pose.hpp"

namespace Unicorn
{
namespace Xr
{
	class Entity :
		public Utils::auto_shared<Entity>
	{
		friend class Root;

		public:
			// TODO: Events, or whatever.
			// TODO: BoundingBoxes

			//template <typename T>
			//using PropertyChangedHandler = typename void(T old, T new);

			Entity();
			Entity(const std::string &name);

			virtual ~Entity();

			std::weak_ptr<Entity> GetParent() const;
			const std::unordered_set<std::shared_ptr<Entity>> &GetChildren() const;
			const std::string &GetName() const;
			const Pose &GetPose() const;

			void SetParent(std::weak_ptr<Entity> parent);

			bool AddChild(std::shared_ptr<Entity> child);
			bool RemoveChild(std::shared_ptr<Entity> child);

			void SetName(const std::string &name);
			void SetPose(const Pose &pose);
		protected:
			Ogre::SceneNode *GetSceneNode();
			virtual void UpdateSceneNode();
		private:
			//boost::signals2::signal<PropertyChangedHandler<std::weak_ptr<Entity>>> ParentChanged;

			std::weak_ptr<Entity> mParent;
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
