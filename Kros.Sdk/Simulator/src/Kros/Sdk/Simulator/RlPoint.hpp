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

#ifndef Kros_Sdk_Simulator_RlPoint_hpp
#define Kros_Sdk_Simulator_RlPoint_hpp

#include <Kros/XrUi/Geometry/Space.hpp>

#include "RlPositioning.hpp"

namespace Kros::Sdk::Simulator
{
	//! \brief Represents a point of interest in Real Life (RL).
	class RlPoint :
		public std::enable_shared_from_this<RlPoint>
	{
		public:
			RlPoint(XrUi::Geometry::Space space);

			RlPositioning GetPositioning(const XrUi::Geometry::Space &base) const;
			void SetPositioning(RlPositioning positioning);

			template <typename Handler>
			boost::signals2::connection AddPositioningChangedHandler(XrUi::Geometry::Space base, Handler &&handler) const;
		private:
			class RlPointRelationship;

			XrUi::Geometry::Space mSpace;
			RlPositioning mPositioning;

			mutable boost::signals2::signal<void (const RlPositioning &oldPositioning, const RlPositioning &newPosition)> mPositioningChanged;

			std::shared_ptr<RlPointRelationship> CreateRelationship(XrUi::Geometry::Space base) const;
	};

	class RlPoint::RlPointRelationship
	{
		friend Simulator::RlPoint;

		public:
			RlPointRelationship(XrUi::Geometry::Space base, std::shared_ptr<const RlPoint> point);

			template <typename Handler>
			boost::signals2::connection AddPositioningChangedHandler(Handler &&handler);
		private:
			XrUi::Geometry::Space mBase;
			std::shared_ptr<const RlPoint> mPoint;

			boost::signals2::scoped_connection mPointSpaceRelationChangedConnection;
			boost::signals2::scoped_connection mPointPositioningChangedConnection;

			boost::signals2::signal<void (const RlPositioning &oldPositioning, const RlPositioning &newPosition)> mPositioningChanged;
	};

	template <typename Handler>
	inline boost::signals2::connection RlPoint::RlPointRelationship::AddPositioningChangedHandler(Handler &&handler)
	{
		return mPositioningChanged.connect(std::forward<Handler>(handler));
	}

	template <typename Handler>
	inline boost::signals2::connection RlPoint::AddPositioningChangedHandler(XrUi::Geometry::Space base, Handler &&handler) const
	{
		std::shared_ptr<RlPointRelationship> relationship = CreateRelationship(std::move(base));
		
		return
			relationship->AddPositioningChangedHandler
			(
				[
					relationship { std::move(relationship) },
					handler { std::move(handler) }
				]
				(const auto &oldPositioning, const auto &newPositioning)
				{
					handler(oldPositioning, newPositioning);
				}
			);
	}
}

#endif
