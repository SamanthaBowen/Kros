#ifndef Unicorn_Xr_Gestures_RelativePush_hpp
#define Unicorn_Xr_Gestures_RelativePush_hpp

#include <boost/signals2/connection.hpp>
#include <boost/signals2/signal.hpp>

#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/Pose.hpp"
#include "Unicorn/Xr/Geometry/Sphere.hpp"

#include "Push.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Gestures
{
	class RelativePush :
		public std::enable_shared_from_this<RelativePush>
	{
		public:
			RelativePush(const std::shared_ptr<Push> &absolute, const std::shared_ptr<Entity> &origin);

			Geometry::Box GetBox() const;
			boost::qvm::vec<double, 3> GetDirection() const;
			std::shared_ptr<Push> GetAbsolute() const;

			template <typename Func>
			boost::signals2::connection AddBoxChangedHandler(Func &&func) { return mBoxChanged.connect(func); }
			template <typename Func>
			void RemoveBoxChangedHandler(Func &&func) { mBoxChanged.disconnect(func); }
		private:
			boost::signals2::signal<void ()> mUpdated;
			boost::signals2::signal<void (const Geometry::Box &, const Geometry::Box &)> mBoxChanged;

			std::shared_ptr<Push> mAbsolute;
			std::shared_ptr<Entity> mOrigin;

			boost::signals2::scoped_connection mAbsoluteBoxChangedConnection;
			boost::signals2::scoped_connection mOriginAbsolutePoseChangedConnection;
	};
}
}
}

#endif
