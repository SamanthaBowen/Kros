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
	class Widget;

	template <typename TGesture>
	class RelativeGesture;

	namespace Gestures
	{
		class Gesture :
			public std::enable_shared_from_this<Gesture>
		{
			friend class Unicorn::Xr::Entity;

			public:
				bool GetMade() const;

				template <typename Func>
				boost::signals2::connection AddUnmadeHandler(Func &&func) { return mUnmade.connect(func); }
				template <typename Func>
				void RemoveUnmadeHandler(Func &&func) { mUnmade.disconnect(func); }
			protected:
				boost::signals2::signal<void ()> mUpdated;

				Gesture();
				virtual ~Gesture() = default;

				virtual void Propogate(std::shared_ptr<Entity> entity) = 0;
				void Target(std::shared_ptr<Entity> entity);
				void Untarget(std::shared_ptr<Entity> entity);
				void Unmake();

				template <typename Func>
				boost::signals2::connection AddUpdatedHandler(Func &&func) { return mUpdated.connect(func); }
			private:
				bool mMade;
				boost::signals2::signal<void ()> mUnmade;
		};
	}
}
}

#endif
