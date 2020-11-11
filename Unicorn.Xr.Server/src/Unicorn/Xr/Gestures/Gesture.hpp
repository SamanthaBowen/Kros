#ifndef Unicorn_Xr_Gestures_Gesture_hpp
#define Unicorn_Xr_Gestures_Gesture_hpp

#include <memory>
#include <unordered_map>
#include <unordered_set>

#include <boost/signals2/signal.hpp>

namespace Unicorn::Xr
{
	class Entity;
	class Root;
	class Viewer;

	namespace Gestures
	{
		/*!
			\brief Base class of all gestures.
		*/
		class Gesture :
			public std::enable_shared_from_this<Gesture>
		{
			friend class Unicorn::Xr::Root;

			public:
				/*!
					\brief Get the Viewer that is making this gesture.
				*/
				Viewer *GetViewer() const;

				/*!
					\brief Get whether this gesture is still being made.
				*/
				bool GetIsMade() const;

				template <typename Func>
				boost::signals2::connection AddUnmadeHandler(Func &&func) { return mUnmade.connect(func); }
				template <typename Func>
				void RemoveUnmadeHandler(Func &&func) { mUnmade.disconnect(func); }
			protected:
				boost::signals2::signal<void ()> mUpdated;

				Gesture(Viewer *viewer);
				virtual ~Gesture();

				void Target(Entity *entity);
				void Untarget(Entity *entity);

				/*!
					\brief Stop making this gesture.
				*/
				void Unmake();

				template <typename Func>
				boost::signals2::connection AddUpdatedHandler(Func &&func) { return mUpdated.connect(func); }
			private:
				struct TargetInfo;

				Viewer *mViewer;
				bool mIsMade;
				boost::signals2::signal<void ()> mUnmade;
				std::unordered_set<Entity*> mTargets;
				std::unordered_map<Entity*, TargetInfo> mTargetInfos;

				virtual void InjectInto(Root *root) = 0;
		};
	}
}

#include "Unicorn/Xr/Viewer.hpp"

#endif
