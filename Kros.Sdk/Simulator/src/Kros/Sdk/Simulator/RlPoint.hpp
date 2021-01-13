#ifndef Unicorn_Sdk_Simulator_RlPoint_hpp
#define Unicorn_Sdk_Simulator_RlPoint_hpp

#include <Unicorn/Xr/Geometry/Space.hpp>

#include "RlPositioning.hpp"

namespace Unicorn::Sdk::Simulator
{
	//! \brief Represents a point of interest in Real Life (RL).
	class RlPoint :
		public std::enable_shared_from_this<RlPoint>
	{
		public:
			RlPoint(Xr::Geometry::Space space);

			RlPositioning GetPositioning(const Xr::Geometry::Space &base) const;
			void SetPositioning(RlPositioning positioning);

			template <typename Handler>
			boost::signals2::connection AddPositioningChangedHandler(Xr::Geometry::Space base, Handler &&handler) const;
		private:
			class RlPointRelationship;

			Xr::Geometry::Space mSpace;
			RlPositioning mPositioning;

			mutable boost::signals2::signal<void (const RlPositioning &oldPositioning, const RlPositioning &newPosition)> mPositioningChanged;

			std::shared_ptr<RlPointRelationship> CreateRelationship(Xr::Geometry::Space base) const;
	};

	class RlPoint::RlPointRelationship
	{
		friend Simulator::RlPoint;

		public:
			RlPointRelationship(Xr::Geometry::Space base, std::shared_ptr<const RlPoint> point);

			template <typename Handler>
			boost::signals2::connection AddPositioningChangedHandler(Handler &&handler);
		private:
			Xr::Geometry::Space mBase;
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
	inline boost::signals2::connection RlPoint::AddPositioningChangedHandler(Xr::Geometry::Space base, Handler &&handler) const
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
