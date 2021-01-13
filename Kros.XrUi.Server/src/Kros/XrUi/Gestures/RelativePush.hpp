#ifndef Unicorn_Xr_Gestures_RelativePush_hpp
#define Unicorn_Xr_Gestures_RelativePush_hpp

#include <boost/signals2/connection.hpp>
#include <boost/signals2/signal.hpp>

#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/Pose.hpp"
#include "Unicorn/Xr/Geometry/Sphere.hpp"

#include "PushInfo.hpp"

namespace Unicorn::Xr::Gestures
{
	class Push;

	class RelativePush :
		public std::enable_shared_from_this<RelativePush>
	{
		public:
			RelativePush(const std::shared_ptr<Push> &absolute, Geometry::Space base);

			std::optional<Geometry::Box> GetBox() const;
			std::optional<boost::qvm::vec<double, 3>> GetDirection() const;

			std::shared_ptr<Push> GetAbsolute() const;

			template <typename Func>
			boost::signals2::connection AddInfoChangedHandler(Func &&func);
		private:
			boost::signals2::signal
			<
				void
				(
					const std::optional<PushInfo> &,
					const std::optional<PushInfo> &
				)
			>
			mInfoChanged;

			std::shared_ptr<Push> mAbsolute;
			Geometry::Space mBase;
			std::optional<PushInfo> mCurrentInfo;

			boost::signals2::scoped_connection mSpaceRelationChangedConnection;
			boost::signals2::scoped_connection mAbsoluteInfoChangedConnection;

			void Update();
	};

	template <typename Handler>
	inline boost::signals2::connection RelativePush::AddInfoChangedHandler(Handler &&handler)
	{
		return
			mInfoChanged.connect
			(
				[thisSp { shared_from_this() }, handler { std::forward<Handler>(handler) }]
				(const auto &os, const auto &ns)
				{
					handler(os, ns);
				}
			);
	}
}

#endif
