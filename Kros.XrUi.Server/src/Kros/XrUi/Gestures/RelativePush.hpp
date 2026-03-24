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

#ifndef Kros_XrUi_Gestures_RelativePush_hpp
#define Kros_XrUi_Gestures_RelativePush_hpp

#include <boost/signals2/connection.hpp>
#include <boost/signals2/signal.hpp>

#include "Kros/XrUi/Entity.hpp"
#include "Kros/XrUi/Pose.hpp"
#include "Kros/XrUi/Geometry/Sphere.hpp"

#include "PushInfo.hpp"

namespace Kros::XrUi::Gestures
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
