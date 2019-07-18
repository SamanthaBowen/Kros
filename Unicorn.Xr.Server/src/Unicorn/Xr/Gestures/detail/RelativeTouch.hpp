#ifndef Unicorn_Xr_Gestures_detail_RelativeTouch_hpp
#define Unicorn_Xr_Gestures_detail_RelativeTouch_hpp

#include <memory>

#include <boost/signals2/connection.hpp>
#include <boost/signals2/signal.hpp>

#include "Unicorn/Xr/Geometry/Space.hpp"
#include "Unicorn/Xr/Geometry/Sphere.hpp"

namespace Unicorn::Xr::Gestures
{
	class Touch;

	namespace detail
	{
		class RelativeTouch :
			public std::enable_shared_from_this<RelativeTouch>
		{
			public:
				RelativeTouch(std::shared_ptr<Touch> absolute, Geometry::Space base);

				std::optional<Geometry::Sphere> GetSphere() const;

				template <typename Handler>
				boost::signals2::connection AddSphereChangedHandler(Handler &&handler);
			private:
				boost::signals2::signal
				<
					void
					(
						const std::optional<Geometry::Sphere> &,
						const std::optional<Geometry::Sphere> &
					)
				>
				mSphereChanged;

				std::shared_ptr<Touch> mAbsolute;
				Geometry::Space mBase;
				std::optional<Geometry::Sphere> mCurrentSphere;

				boost::signals2::scoped_connection mSpaceRelationChangedConnection;
				boost::signals2::scoped_connection mAbsoluteSphereChangedConnection;

				void Update();
		};

		template <typename Handler>
		boost::signals2::connection RelativeTouch::AddSphereChangedHandler(Handler &&handler)
		{
			return
				mSphereChanged.connect
				(
					[thisSp { shared_from_this() }, handler { std::forward<Handler>(handler) }]
					(const auto &os, const auto &ns)
					{
						handler(os, ns);
					}
				);
		}
	}
}

#include "../Touch.hpp"

#endif
