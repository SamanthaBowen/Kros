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

#ifndef Kros_XrUi_Styling_LogicalBoxThickness_hpp
#define Kros_XrUi_Styling_LogicalBoxThickness_hpp

#include "Kros/XrUi/Geometry/BoxThickness.hpp"
#include "Flow.hpp"

namespace Kros::XrUi::Styling
{
	//! \brief Describes a thickness length for each side of a 3D box, but each side is specified logically rather than physically.
	struct LogicalBoxThickness
	{
		Geometry::Length PrimaryPrevious;
		Geometry::Length PrimaryNext;
		Geometry::Length SecondaryPrevious;
		Geometry::Length SecondaryNext;
		Geometry::Length Back;
		Geometry::Length Front;

		// TODO: Document that some of these constructors are very similar to CSS shorthand properties.
		
		constexpr LogicalBoxThickness
		(
			Geometry::Length primaryPrevious,
			Geometry::Length primaryNext,
			Geometry::Length secondaryPrevious,
			Geometry::Length secondaryNext,
			Geometry::Length back,
			Geometry::Length front
		);
		
		constexpr LogicalBoxThickness
		(
			std::pair<Geometry::Length, Geometry::Length> primary,
			std::pair<Geometry::Length, Geometry::Length> secondary,
			std::pair<Geometry::Length, Geometry::Length> tertiary
		);
		
		constexpr bool operator ==(const LogicalBoxThickness &rhs) const;
		constexpr bool operator !=(const LogicalBoxThickness &rhs) const;
		
		Geometry::BoxThickness Compute(const Flow &flow) const;
	};
	
	inline constexpr LogicalBoxThickness::LogicalBoxThickness
	(
		Geometry::Length primaryPrevious,
		Geometry::Length primaryNext,
		Geometry::Length secondaryPrevious,
		Geometry::Length secondaryNext,
		Geometry::Length back,
		Geometry::Length front
	) :
		PrimaryPrevious(primaryPrevious),
		PrimaryNext(primaryNext),
		SecondaryPrevious(secondaryPrevious),
		SecondaryNext(secondaryNext),
		Back(back),
		Front(front)
	{
	}
	
	inline constexpr LogicalBoxThickness::LogicalBoxThickness
	(
		std::pair<Geometry::Length, Geometry::Length> primary,
		std::pair<Geometry::Length, Geometry::Length> secondary,
		std::pair<Geometry::Length, Geometry::Length> tertiary
	) :
		PrimaryPrevious(primary.first),
		PrimaryNext(primary.second),
		SecondaryPrevious(secondary.first),
		SecondaryNext(secondary.second),
		Back(tertiary.first),
		Front(tertiary.second)
	{
	}
	
	inline constexpr bool LogicalBoxThickness::operator ==(const LogicalBoxThickness &rhs) const
	{
		return
			(PrimaryPrevious == rhs.PrimaryPrevious) and
			(PrimaryNext == rhs.PrimaryNext) and
			(SecondaryPrevious == rhs.SecondaryPrevious) and
			(SecondaryNext == rhs.SecondaryNext) and
			(Back == rhs.Back) and
			(Front == rhs.Front);
	}
	
	inline constexpr bool LogicalBoxThickness::operator !=(const LogicalBoxThickness &rhs) const
	{
		return
			(PrimaryPrevious != rhs.PrimaryPrevious) or
			(PrimaryNext != rhs.PrimaryNext) or
			(SecondaryPrevious != rhs.SecondaryPrevious) or
			(SecondaryNext != rhs.SecondaryNext) or
			(Back != rhs.Back) or
			(Front != rhs.Front);
	}
	
	inline Geometry::BoxThickness LogicalBoxThickness::Compute(const Flow &flow) const
	{
		Geometry::BoxThickness result;
		
		switch (flow.Orientation)
		{
			case Orientation::Horizontal:
			{
				switch (flow.PrimaryLinearDirection)
				{
					case LinearDirection::Negative:
						result.Left = PrimaryNext;
						result.Right = PrimaryPrevious;
						break;
					case LinearDirection::Positive:
						result.Left = PrimaryPrevious;
						result.Right = PrimaryNext;
						break;
				}
				
				switch (flow.SecondaryLinearDirection)
				{
					case LinearDirection::Negative:
						result.Bottom = SecondaryNext;
						result.Top = SecondaryPrevious;
						break;
					case LinearDirection::Positive:
						result.Bottom = SecondaryPrevious;
						result.Top = SecondaryNext;
						break;
				}
			}
				break;
			case Orientation::Vertical:
			{
				switch (flow.SecondaryLinearDirection)
				{
					case LinearDirection::Negative:
						result.Left = SecondaryNext;
						result.Right = SecondaryPrevious;
						break;
					case LinearDirection::Positive:
						result.Left = SecondaryPrevious;
						result.Right = SecondaryNext;
						break;
				}
				
				switch (flow.PrimaryLinearDirection)
				{
					case LinearDirection::Negative:
						result.Bottom = PrimaryNext;
						result.Top = PrimaryPrevious;
						break;
					case LinearDirection::Positive:
						result.Bottom = PrimaryPrevious;
						result.Top = PrimaryNext;
						break;
				}
			}
				break;
		}

		result.Back = Back;
		result.Front = Front;
		
		return result;
	}
}

#endif
