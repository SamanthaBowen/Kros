#ifndef Unicorn_Xr_Gestures_RelativeGrab_hpp
#define Unicorn_Xr_Gestures_RelativeGrab_hpp

#include <boost/signals2/connection.hpp>
#include <boost/signals2/signal.hpp>

#include "Grab.hpp"
#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/Pose.hpp"
#include "Unicorn/Xr/Geometry/Sphere.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Gestures
{
	class RelativeGrab
	{
		public:
			RelativeGrab(const std::shared_ptr<Grab> &absolute, const std::shared_ptr<Entity> &origin);

			std::shared_ptr<Entity> GetTarget() const;
			Pose GetPose() const;
			Pose GetOriginalPose() const;

			std::shared_ptr<Grab> GetAbsolute() const;

			template <typename Func>
			boost::signals2::connection AddPoseChangedHandler(Func &&func) { return mPoseChanged.connect(func); }
			template <typename Func>
			void RemovePoseChangedHandler(Func &&func) { mPoseChanged.disconnect(func); }
		private:
			std::shared_ptr<Grab> mAbsolute;
			std::shared_ptr<Entity> mOrigin;
			Pose mPoseOriginal;
			boost::signals2::scoped_connection mAbsolutePoseChangedConnection;
			boost::signals2::scoped_connection mOriginAbsolutePoseChangedConnection;

			boost::signals2::signal<void ()> mUpdated;
			boost::signals2::signal<void (const Pose &, const Pose &)> mPoseChanged;
	};
}
}
}

#endif
