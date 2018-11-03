#ifndef Unicorn_Xr_Gestures_Gesture_hpp
#define Unicorn_Xr_Gestures_Gesture_hpp

#include <memory>
#include <unordered_map>
#include <unordered_set>

#include <boost/signals2/signal.hpp>

namespace Unicorn::Xr
{
	class Entity;
	class Viewer;

	namespace Gestures
	{
		class Gesture :
			public std::enable_shared_from_this<Gesture>
		{
			friend class Unicorn::Xr::Entity;

			public:
				std::shared_ptr<Viewer> GetViewer() const;
				bool GetIsMade() const;

				template <typename Func>
				boost::signals2::connection AddUnmadeHandler(Func &&func) { return mUnmade.connect(func); }
				template <typename Func>
				void RemoveUnmadeHandler(Func &&func) { mUnmade.disconnect(func); }
			protected:
				boost::signals2::signal<void ()> mUpdated;

				Gesture(const std::shared_ptr<Viewer> &viewer);
				virtual ~Gesture() = default;

				void Target(Entity *entity);
				void Untarget(Entity *entity);
				void Unmake();

				template <typename Func>
				boost::signals2::connection AddUpdatedHandler(Func &&func) { return mUpdated.connect(func); }
			private:
				std::shared_ptr<Viewer> mViewer;
				bool mIsMade;
				boost::signals2::signal<void ()> mUnmade;
				std::unordered_set<Entity*> mTargets;
				std::unordered_map<Entity*, boost::signals2::scoped_connection> mTargetsDestroyedConnections;

				virtual void InjectInto(Entity *entity) = 0;
		};
	}
}

#include "Unicorn/Xr/Viewer.hpp"

#endif
