#ifndef Unicorn_Xr_Gestures_RelativeGrab_hpp
#define Unicorn_Xr_Gestures_RelativeGrab_hpp

#include <vector>
#include <boost/signals2/connection.hpp>
#include <boost/signals2/signal.hpp>

#include "../Pose.hpp"
#include "../Geometry/Sphere.hpp"

#include "Grab.hpp"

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
		private:
			std::shared_ptr<Grab> mAbsolute;
			std::shared_ptr<Entity> mOrigin;
			Pose mPoseOriginal;
			std::vector<boost::signals2::scoped_connection> mOriginPoseChangedConnections;

			boost::signals2::signal<void ()> mUpdated;
	};
}
}
}

#endif
