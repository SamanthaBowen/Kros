#ifndef Unicorn_Xr_Entity_hpp
#define Unicorn_Xr_Entity_hpp

#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include <boost/signals2/signal.hpp>
#include <Utils/auto_shared.hpp>
#include "OgreSceneNode.h"

#include "Pose.hpp"
#include "Geometry/Box.hpp"
#include "Gestures/Gesture.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace Gestures
	{
		class Gesture;
	}

	class Root;

	class Entity :
		public Utils::auto_shared<Entity>
	{
		friend class Root;

		public:
			Entity();
			Entity(const std::string &name);

			virtual ~Entity();

			std::weak_ptr<Entity> GetParent() const;
			std::weak_ptr<Root> GetRoot() const;
			void SetParent(std::weak_ptr<Entity> parent);

			template <typename Func>
			boost::signals2::connection AddParentChangedHandler(Func &&func) { return mParentChanged.connect(func); }
			template <typename Func>
			void RemoveParentChangedHandler(Func &&func) { mParentChanged.disconnect(func); }

			const std::unordered_set<std::shared_ptr<Entity>> &GetChildren() const;

			const std::string &GetName() const;
			void SetName(const std::string &name);

			template <typename Func>
			boost::signals2::connection AddNameChangedHandler(Func &&func) { return mNameChanged.connect(func); }
			template <typename Func>
			void RemoveNameChangedHandler(Func &&func) { mNameChanged.disconnect(func); }

			const Pose &GetPose() const;
			void SetPose(const Pose &pose);

			template <typename Func>
			boost::signals2::connection AddPoseChangedHandler(Func &&func) { return mPoseChanged.connect(func); }
			template <typename Func>
			void RemovePoseChangedHandler(Func &&func) { mPoseChanged.disconnect(func); }

			const Geometry::Box &GetGestureBoundingBox() const;

			template <typename Func>
			boost::signals2::connection AddGestureBoundingBoxChangedHandler(Func &&func) { return mBoundingBoxGestureChanged.connect(func); }

			template <typename Func>
			void RemoveGestureBoundingBoxChangedHandler(Func &&func) { mBoundingBoxGestureChanged.disconnect(func); }
		protected:
			template <typename T>
			T AddChild(T &&child)
			{
				AddChildImpl(child);
				return child;
			}

			bool RemoveChild(std::shared_ptr<Entity> child);

			template <typename Func>
			boost::signals2::connection AddChildAddedHandler(Func &&func) { return mChildAdded.connect(func); }

			template <typename Func>
			void RemoveChildAddedHandler(Func &&func) { mChildAdded.disconnect(func); }

			template <typename Func>
			boost::signals2::connection AddChildRemovedHandler(Func &&func) { return mChildRemoved.connect(func); }

			template <typename Func>
			void RemoveChildRemovedHandler(Func &&func) { mChildRemoved.disconnect(func); }

			void SetGestureBoundingBox(const Geometry::Box &box);

			virtual void OnGestureMade(std::shared_ptr<Gestures::Gesture> gesture);
			virtual void OnGestureUnmade(std::shared_ptr<Gestures::Gesture> gesture);

			Ogre::SceneNode *GetSceneNode();
			virtual void UpdateSceneNode();
		private:
			struct GestureInfo
			{
				std::shared_ptr<Gestures::Gesture> GestureLocal;
				boost::signals2::scoped_connection UpdatedConnection;
				boost::signals2::scoped_connection UnmadeConnection;
			};

			boost::signals2::signal<void (std::weak_ptr<Entity>, std::weak_ptr<Entity>)> mParentChanged;
			boost::signals2::signal<void (std::shared_ptr<Entity>)> mChildAdded;
			boost::signals2::signal<void (std::shared_ptr<Entity>)> mChildRemoved;
			boost::signals2::signal<void (const std::string &, const std::string &)> mNameChanged;
			boost::signals2::signal<void (const Pose &, const Pose &)> mPoseChanged;
			boost::signals2::signal<void (const Geometry::Box &, const Geometry::Box &)> mBoundingBoxGestureChanged;

			std::weak_ptr<Entity> mParent;
			std::unordered_set<std::shared_ptr<Entity>> mChildren;
			std::string mName;
			Pose mPose;
			Geometry::Box mBoundingBoxGesture;

			std::unordered_map<std::shared_ptr<Gestures::Gesture>, GestureInfo> mGestureInfosByBase;

			Ogre::SceneNode *mSceneNode;

			void AddChildImpl(std::shared_ptr<Entity> child);

			void InjectGesture(std::shared_ptr<Gestures::Gesture> gesture);
			void InjectGesturePropogate(std::shared_ptr<Gestures::Gesture> gestureLocal);

			Ogre::SceneManager *GetSceneManager();
			void UpdateSceneNodes();
	};
}
}

#include "Root.hpp"

#endif
