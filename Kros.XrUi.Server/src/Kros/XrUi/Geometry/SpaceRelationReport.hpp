#ifndef Kros_XrUi_Geometry_SpaceRelationReport_hpp
#define Kros_XrUi_Geometry_SpaceRelationReport_hpp

#include <chrono>
#include "SpaceRelation.hpp"

namespace Kros::XrUi::Geometry
{
	//! \brief Represents a SpaceRelation with a timestamp indicating when the relation was correct.
	struct SpaceRelationReport
	{
		std::chrono::steady_clock::time_point Time;
		SpaceRelation Value;

		SpaceRelationReport(std::chrono::steady_clock::time_point time, const SpaceRelation &value);
	};

	inline SpaceRelationReport::SpaceRelationReport
	(
		std::chrono::steady_clock::time_point time,
		const SpaceRelation &value
	) :
		Time(time),
		Value(value)
	{
	}
}

#endif
