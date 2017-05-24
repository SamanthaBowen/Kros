#ifndef Unicorn_Xr_Gestures_RelativeGesture_hpp
#define Unicorn_Xr_Gestures_RelativeGesture_hpp

#include <memory>
#include <boost/signals2/connection.hpp>

#include "../Entity.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Gestures
{
	template <typename TGesture>
	class RelativeGesture :
		public TGesture
	{
		protected:
			RelativeGesture(std::shared_ptr<TGesture> baseGesture, std::shared_ptr<Entity> entity) :
				mBaseGesture(baseGesture),
				mEntity(entity)
			{
				mBaseUnmadeConnection = baseGesture->AddUnmadeHandler
				(
					[this]()
					{
						mBaseUnmadeConnection.disconnect();
						mEntityPoseChangedConnection.disconnect();
						HandleUnmade();
						Gesture::Unmake();
					}
				);

				mEntityPoseChangedConnection = entity->AddPoseChangedHandler([this](auto &&o, auto &&n) { HandleEntityPoseChanged(o, n); });
			}

			virtual ~RelativeGesture() = default;

			virtual void HandleUnmade() {};
			virtual void HandleEntityPoseChanged(const Pose &oldPose, const Pose &newPose) {};
		protected:
			const std::shared_ptr<TGesture> mBaseGesture;
			const std::shared_ptr<Entity> mEntity;
		private:
			boost::signals2::scoped_connection mBaseUnmadeConnection;
			boost::signals2::scoped_connection mEntityPoseChangedConnection;
	};
}
}
}

#endif
