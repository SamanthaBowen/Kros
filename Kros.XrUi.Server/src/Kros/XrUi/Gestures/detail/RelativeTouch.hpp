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

#ifndef Kros_XrUi_Gestures_detail_RelativeTouch_hpp
#define Kros_XrUi_Gestures_detail_RelativeTouch_hpp

#include <memory>

#include <boost/signals2/connection.hpp>
#include <boost/signals2/signal.hpp>

#include "Kros/XrUi/Geometry/Space.hpp"
#include "Kros/XrUi/Geometry/Sphere.hpp"

namespace Kros::XrUi::Gestures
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
