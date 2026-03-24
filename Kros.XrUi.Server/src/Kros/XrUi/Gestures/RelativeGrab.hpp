/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_Gestures_RelativeGrab_hpp
#define Kros_XrUi_Gestures_RelativeGrab_hpp

#include <boost/signals2/connection.hpp>
#include <boost/signals2/signal.hpp>

#include "Kros/XrUi/Entity.hpp"
#include "Kros/XrUi/Pose.hpp"
#include "Kros/XrUi/Geometry/Sphere.hpp"

#include "GrabInfo.hpp"

namespace Kros::XrUi::Gestures
{
	class Grab;

	class RelativeGrab :
		public std::enable_shared_from_this<RelativeGrab>
	{
		public:
			RelativeGrab(const std::shared_ptr<Grab> &absolute, Geometry::Space base);

			Entity *GetTarget() const;
			std::optional<Pose> GetPose() const;

			std::shared_ptr<Grab> GetAbsolute() const;

			template <typename Func>
			boost::signals2::connection AddInfoChangedHandler(Func &&func);

			template <typename Func>
			boost::signals2::connection AddPoseChangedHandler(Func &&func);
		private:
			boost::signals2::signal
			<
				void
				(
					const std::optional<GrabInfo> &,
					const std::optional<GrabInfo> &
				)
			>
			mInfoChanged;

			std::shared_ptr<Grab> mAbsolute;
			Geometry::Space mBase;
			std::optional<GrabInfo> mCurrentInfo;

			boost::signals2::scoped_connection mSpaceRelationChangedConnection;
			boost::signals2::scoped_connection mAbsoluteInfoChangedConnection;

			void Update();
	};

	template <typename Handler>
	inline boost::signals2::connection RelativeGrab::AddInfoChangedHandler(Handler &&handler)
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

	template <typename Handler>
	inline boost::signals2::connection RelativeGrab::AddPoseChangedHandler(Handler &&handler)
	{
		return
			AddInfoChangedHandler
			(
				[handler { std::forward<Handler>(handler) }]
				(const auto &oi, const auto &ni)
				{
					std::optional<Pose> op;
					std::optional<Pose> np;

					if (oi)
						op = oi->GetPose();
					if (ni)
						np = ni->GetPose();

					if (op != np)
						handler(op, np);
				}
			);
	}
}

#include "Grab.hpp"

#endif
