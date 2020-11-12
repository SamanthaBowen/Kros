#ifndef Unicorn_Xr_Layout_BoxThicknessSpec_hpp
#define Unicorn_Xr_Layout_BoxThicknessSpec_hpp

#include "Unicorn/Xr/Geometry/BoxThickness.hpp"
#include "Unicorn/Xr/Geometry/Quantities.hpp"

#include "Flow.hpp"

namespace Unicorn::Xr::Layout
{
	// TODO: Obsolete, merge with Geometry/Styling.

	enum class AxisMode
	{
		Logical,
		Physical
	};
	
	/*!
		\brief Represents a specification of thicknesses of each side of the box.
	*/
	struct BoxThicknessSpec
	{
		AxisMode AxisMode;
		Geometry::Length PrimaryPrevious;
		Geometry::Length PrimaryNext;
		Geometry::Length SecondaryPrevious;
		Geometry::Length SecondaryNext;
		Geometry::Length Back;
		Geometry::Length Front;

		// TODO: Document that some of these constructors are very similar to CSS shorthand properties.
		
		BoxThicknessSpec(const Geometry::BoxThickness& boxThickness);
		
		constexpr BoxThicknessSpec();
		constexpr BoxThicknessSpec(Geometry::Length thickness);
		constexpr explicit BoxThicknessSpec(enum AxisMode axisMode);
		constexpr explicit BoxThicknessSpec(enum AxisMode axisMode, Geometry::Length thickness);

		constexpr explicit BoxThicknessSpec
		(
			enum AxisMode axisMode,
			Geometry::Length primaryPrevious,
			Geometry::Length primaryNext,
			Geometry::Length secondaryPrevious,
			Geometry::Length secondaryNext,
			Geometry::Length back,
			Geometry::Length front
		);
		
		Geometry::BoxThickness Calculate(const Flow &flow) const;
	};
	
	inline BoxThicknessSpec::BoxThicknessSpec(const Geometry::BoxThickness& boxThickness) :
		BoxThicknessSpec
		(
			AxisMode::Physical,
			X(boxThickness.Values).first, X(boxThickness.Values).second,
			Y(boxThickness.Values).first, Y(boxThickness.Values).second,
			Z(boxThickness.Values).first, Z(boxThickness.Values).second
		)
	{
	}
	
	inline constexpr BoxThicknessSpec::BoxThicknessSpec() :
		BoxThicknessSpec(Geometry::Length::from_value(0))
	{
	}
	
	inline constexpr BoxThicknessSpec::BoxThicknessSpec(Geometry::Length thickness) :
		BoxThicknessSpec(AxisMode::Physical, thickness)
	{
	}
	
	inline constexpr BoxThicknessSpec::BoxThicknessSpec(enum AxisMode axisMode) :
		BoxThicknessSpec(axisMode, Geometry::Length::from_value(0))
	{
	}
	
	inline constexpr BoxThicknessSpec::BoxThicknessSpec(enum AxisMode axisMode, Geometry::Length thickness) :
		BoxThicknessSpec
		(
			axisMode,
			thickness, thickness,
			thickness, thickness,
			thickness, thickness
		)
	{
	}
	
	inline constexpr BoxThicknessSpec::BoxThicknessSpec
	(
		enum AxisMode axisMode,
		Geometry::Length primaryPrevious,
		Geometry::Length primaryNext,
		Geometry::Length secondaryPrevious,
		Geometry::Length secondaryNext,
		Geometry::Length back,
		Geometry::Length front
	) :
		AxisMode(axisMode),
		PrimaryPrevious(primaryPrevious),
		PrimaryNext(primaryNext),
		SecondaryPrevious(secondaryPrevious),
		SecondaryNext(secondaryNext),
		Back(back),
		Front(front)
	{
	}
	
	inline Geometry::BoxThickness BoxThicknessSpec::Calculate(const Flow &flow) const
	{
		Geometry::BoxThickness result;
		
		switch (flow.PrimaryLinearDirection)
		{
			case LinearDirection::Decreasing:
				flow.Ps(result.Values).first = PrimaryNext;
				flow.Ps(result.Values).second = PrimaryPrevious;
				break;
			case LinearDirection::Increasing:
				flow.Ps(result.Values).first = PrimaryPrevious;
				flow.Ps(result.Values).second = PrimaryNext;
				break;
			default:
				throw std::logic_error("Incomplete Flow");
		}
		
		switch (flow.SecondaryLinearDirection)
		{
			case LinearDirection::Decreasing:
				flow.Ss(result.Values).first = SecondaryNext;
				flow.Ss(result.Values).second = SecondaryPrevious;
				break;
			case LinearDirection::Increasing:
				flow.Ss(result.Values).first = SecondaryPrevious;
				flow.Ss(result.Values).second = SecondaryNext;
				break;
			default:
				throw std::logic_error("Incomplete Flow");
		}
		
		Z(result.Values).first = Back;
		Z(result.Values).second = Front;
		
		return result;
	}
}

#endif
