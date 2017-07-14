#ifndef Unicorn_Xr_Gestures_Gesture_hpp
#define Unicorn_Xr_Gestures_Gesture_hpp

#include <memory>
#include <boost/signals2/signal.hpp>

namespace Unicorn
{
namespace Xr
{
	class Entity;

	namespace Viewers
	{
		class Viewer;
	}

	namespace Gestures
	{
		class Gesture :
			public std::enable_shared_from_this<Gesture>
		{
			friend class Unicorn::Xr::Entity;

			public:
				std::shared_ptr<Viewers::Viewer> GetViewer() const;
				bool GetMade() const;

				template <typename Func>
				boost::signals2::connection AddUnmadeHandler(Func &&func) { return mUnmade.connect(func); }
				template <typename Func>
				void RemoveUnmadeHandler(Func &&func) { mUnmade.disconnect(func); }
			protected:
				boost::signals2::signal<void ()> mUpdated;

				Gesture(const std::shared_ptr<Viewers::Viewer> &viewer);
				virtual ~Gesture() = default;

				void Target(std::shared_ptr<Entity> entity);
				void Untarget(std::shared_ptr<Entity> entity);
				void Unmake();

				virtual void Propogate(std::shared_ptr<Entity> entity) = 0;

				template <typename Func>
				boost::signals2::connection AddUpdatedHandler(Func &&func) { return mUpdated.connect(func); }
			private:
				std::shared_ptr<Viewers::Viewer> mViewer;
				bool mMade;
				boost::signals2::signal<void ()> mUnmade;
		};
	}
}
}

#include "Unicorn/Xr/Viewers/Viewer.hpp"

#endif
