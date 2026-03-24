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
