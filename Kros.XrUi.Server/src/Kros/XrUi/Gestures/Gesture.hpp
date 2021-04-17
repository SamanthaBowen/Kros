#ifndef Kros_XrUi_Gestures_Gesture_hpp
#define Kros_XrUi_Gestures_Gesture_hpp

#include <memory>
#include <unordered_map>
#include <unordered_set>

#include <boost/signals2/signal.hpp>

namespace Kros::XrUi
{
	class Entity;
	class Root;
	class Viewer;

	namespace Gestures
	{
		//! \brief Base class of all gestures.
		class Gesture :
			public std::enable_shared_from_this<Gesture>
		{
			friend class Kros::XrUi::Root;

			public:
				//! \brief Get the Viewer that is making this gesture.
				Viewer *GetViewer() const;

				Root *GetRoot() const;

				//! \brief Get whether this gesture is still being made.
				bool GetIsMade() const;

				//! \param handler A function object with the signiture `void ()`.
				template <typename Handler>
				boost::signals2::connection AddUnmadeHandler(Handler &&handler);

				template <typename Handler>
				void RemoveUnmadeHandler(Handler &&handler);
			protected:
				boost::signals2::signal<void ()> mUpdated;

				Gesture(Viewer *viewer);
				virtual ~Gesture();

				const std::unordered_set<Entity *> &GetTargets();
				void Target(Entity *entity);
				void Untarget(Entity *entity);

				/*!
					\brief Stop making this gesture.
				*/
				void Unmake();

				template <typename Func>
				boost::signals2::connection AddUpdatedHandler(Func &&func) { return mUpdated.connect(func); }
			private:
				struct TargetInfo
				{
					boost::signals2::scoped_connection EffectiveIsPresentedChangedConnection;
					boost::signals2::scoped_connection DestroyedConnection;

					TargetInfo
					(
						boost::signals2::scoped_connection effectiveIsPresentedChangedConnection, boost::signals2::scoped_connection destroyedConnection
					);
				};

				Viewer *mViewer;
				bool mIsMade;
				boost::signals2::signal<void ()> mUnmade;
				std::unordered_set<Entity*> mTargets;
				std::unordered_map<Entity*, TargetInfo> mTargetInfos;
				Root *mRoot;

				virtual void InjectInto(Root *root) = 0;
				virtual void HandleEntityTargeted(Entity *entity) {}
				virtual void HandleEntityUntargeted(Entity *entity) {}
		};

		template <typename Handler>
		inline boost::signals2::connection Gesture::AddUnmadeHandler(Handler &&handler)
		{
			return mUnmade.connect(std::forward<Handler>(handler));
		}

		template <typename Handler>
		inline void Gesture::RemoveUnmadeHandler(Handler &&handler)
		{
			mUnmade.disconnect(std::forward<Handler>(handler));
		}

		inline const std::unordered_set<Entity *> &Gesture::GetTargets()
		{
			return mTargets;
		}
	}
}

#include "Kros/XrUi/Viewer.hpp"

#endif
