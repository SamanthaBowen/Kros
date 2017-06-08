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
#include "detail/Theme.hpp"

namespace Unicorn
{
namespace Xr
{
	namespace Gestures
	{
		class Gesture;
	}

	class Root;
	class XrSesssion;

	class Entity :
		public Utils::auto_shared<Entity>
	{
		friend class Root;
		friend class XrSession;

		public:
			Entity();
			Entity(const std::string &name);

			virtual ~Entity();

			std::shared_ptr<Entity> GetParent() const;
			std::shared_ptr<Root> GetRoot();
			void SetParent(std::weak_ptr<Entity> parent);

			template <typename Func>
			boost::signals2::connection AddParentChangedHandler(Func &&func) { return mParentChanged.connect(func); }
			template <typename Func>
			void RemoveParentChangedHandler(Func &&func) { mParentChanged.disconnect(func); }

			const std::string &GetName() const;
			void SetName(const std::string &name);

			template <typename Func>
			boost::signals2::connection AddNameChangedHandler(Func &&func) { return mNameChanged.connect(func); }
			template <typename Func>
			void RemoveNameChangedHandler(Func &&func) { mNameChanged.disconnect(func); }

			const Pose &GetPose() const;
			void SetPose(const Pose &pose);

			inline void SetPose(const boost::qvm::vec<double, 3> position)
			{
				SetPose(Pose(position));
			}

			template <typename Func>
			boost::signals2::connection AddPoseChangedHandler(Func &&func) { return mPoseChanged.connect(func); }
			template <typename Func>
			void RemovePoseChangedHandler(Func &&func) { mPoseChanged.disconnect(func); }

			bool GetVisible() const;
			void SetVisible(bool visible);

			const Geometry::Box &GetGestureBoundingBox() const;

			template <typename Func>
			boost::signals2::connection AddGestureBoundingBoxChangedHandler(Func &&func) { return mBoundingBoxGestureChanged.connect(func); }

			template <typename Func>
			void RemoveGestureBoundingBoxChangedHandler(Func &&func) { mBoundingBoxGestureChanged.disconnect(func); }
		protected:
			const std::unordered_set<std::shared_ptr<Entity>> &GetChildren() const;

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

			detail::Theme *GetTheme();

			template <typename Func>
			boost::signals2::connection AddThemeChangedHandler(Func &&func) { return mThemeChanged.connect(func); }

			template <typename Func>
			void RemoveThemeChangedHandler(Func &&func) { mThemeChanged.disconnect(func); }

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
			boost::signals2::signal<void (bool, bool)> mVisibleChanged;
			boost::signals2::signal<void (const Geometry::Box &, const Geometry::Box &)> mBoundingBoxGestureChanged;

			std::weak_ptr<Entity> mParent;
			boost::signals2::scoped_connection mParentThemeChangedConnection;
			std::unordered_set<std::shared_ptr<Entity>> mChildren;
			std::string mName;
			Pose mPose;
			bool mVisible;
			bool mVisibleGlobal;
			Geometry::Box mBoundingBoxGesture;

			std::unordered_map<std::shared_ptr<Gestures::Gesture>, GestureInfo> mGestureInfosByBase;

			boost::signals2::signal<void ()> mThemeChanged;
			Ogre::SceneNode *mSceneNode;

			void AddChildImpl(std::shared_ptr<Entity> child);
			void UpdateVisibile();

			void InjectGesture(std::shared_ptr<Gestures::Gesture> gesture);
			void InjectGesturePropogate(std::shared_ptr<Gestures::Gesture> gestureLocal);

			Ogre::SceneManager *GetSceneManager();
			void UpdateSceneNodes();
	};
}
}

#include "Root.hpp"

#endif
