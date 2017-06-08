#ifndef Unicorn_Xr_Gestures_Gesture_hpp
#define Unicorn_Xr_Gestures_Gesture_hpp

#include <memory>
#include <boost/signals2/signal.hpp>

#include "../Entity.hpp"

namespace Unicorn
{
namespace Xr
{
	class Entity;

	namespace Gestures
	{
		class Gesture :
			public std::enable_shared_from_this<Gesture>
		{
			friend class Unicorn::Xr::Entity;

			public:
				template <typename Func>
				boost::signals2::connection AddTargetingChangedHandler(Func &&func) { return mTargetingChanged.connect(func); }

				template <typename Func>
				void RemoveTargetingChangedHandler(Func &&func) { mTargetingChanged.disconnect(func); }

				template <typename Func>
				boost::signals2::connection AddUnmadeHandler(Func &&func) { return mUnmade.connect(func); }

				template <typename Func>
				void RemoveUnmadeHandler(Func &&func) { mUnmade.disconnect(func); }
			protected:
				boost::signals2::signal<void ()> mUpdated;

				virtual ~Gesture() = default;

				virtual std::shared_ptr<Gesture> RelativeTo(std::shared_ptr<Entity> entity) = 0;
				void SetTargeting(bool targeting);
				void Unmake();

				template <typename Func>
				boost::signals2::connection AddUpdatedHandler(Func &&func) { return mUpdated.connect(func); }
			private:
				bool mTargeting;
				boost::signals2::signal<void (bool targets)> mTargetingChanged;
				boost::signals2::signal<void ()> mUnmade;
		};
	}
}
}

#endif
