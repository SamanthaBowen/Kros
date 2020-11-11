#ifndef Unicorn_Xr_Styling_LogicalBoxThickness_hpp
#define Unicorn_Xr_Styling_LogicalBoxThickness_hpp

#include "BoxThickness.hpp"
#include "Flow.hpp"

namespace Unicorn::Xr::Styling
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
		
		BoxThickness Compute(const Flow &flow) const;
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
	
	inline BoxThickness LogicalBoxThickness::Compute(const Flow &flow) const
	{
		BoxThickness result;
		
		switch (flow.PrimaryLinearDirection)
		{
			case LinearDirection::Negative:
				flow.GetPrimaryAxis()(result.Values).first = PrimaryNext;
				flow.GetPrimaryAxis()(result.Values).second = PrimaryPrevious;
				break;
			case LinearDirection::Positive:
				flow.GetPrimaryAxis()(result.Values).first = PrimaryPrevious;
				flow.GetPrimaryAxis()(result.Values).second = PrimaryNext;
				break;
		}
		
		switch (flow.SecondaryLinearDirection)
		{
			case LinearDirection::Negative:
				flow.GetSecondaryAxis()(result.Values).first = SecondaryNext;
				flow.GetSecondaryAxis()(result.Values).second = SecondaryPrevious;
				break;
			case LinearDirection::Positive:
				flow.GetSecondaryAxis()(result.Values).first = SecondaryPrevious;
				flow.GetSecondaryAxis()(result.Values).second = SecondaryNext;
				break;
		}
		
		Z(result.Values).first = Back;
		Z(result.Values).second = Front;
		
		return result;
	}
}

#endif
