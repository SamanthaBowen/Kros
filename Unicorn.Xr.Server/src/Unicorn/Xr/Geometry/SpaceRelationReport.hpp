#ifndef Unicorn_Xr_Geometry_SpaceRelationReport_hpp
#define Unicorn_Xr_Geometry_SpaceRelationReport_hpp

#include <chrono>
#include "SpaceRelation.hpp"

namespace Unicorn::Xr::Geometry
{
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
