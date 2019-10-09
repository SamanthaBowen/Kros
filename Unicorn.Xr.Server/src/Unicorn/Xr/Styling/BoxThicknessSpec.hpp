#ifndef Unicorn_Xr_Styling_BoxThicknessSpec_hpp
#define Unicorn_Xr_Styling_BoxThicknessSpec_hpp

#include "BoxThickness.hpp"
#include "Flow.hpp"

namespace Unicorn::Xr::Styling
{
	enum class AxisMode
	{
		Logical,
		Physical
	};
	
	struct BoxThicknessSpec
	{
		// TODO: Keyword Options.
		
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
		
		switch (AxisMode)
		{
			case AxisMode::Logical:
			{
				switch (flow.PrimaryLinearDirection)
				{
					case LinearDirection::Backward:
						flow.GetPrimaryAxis()(result.Values).first = PrimaryNext;
						flow.GetPrimaryAxis()(result.Values).second = PrimaryPrevious;
						break;
					case LinearDirection::Forward:
						flow.GetPrimaryAxis()(result.Values).first = SecondaryPrevious;
						flow.GetPrimaryAxis()(result.Values).second = SecondaryNext;
						break;
				}
				
				switch (flow.SecondaryLinearDirection)
				{
					case LinearDirection::Backward:
						flow.GetSecondaryAxis()(result.Values).first = SecondaryNext;
						flow.GetSecondaryAxis()(result.Values).second = SecondaryPrevious;
						break;
					case LinearDirection::Forward:
						flow.GetSecondaryAxis()(result.Values).first = SecondaryPrevious;
						flow.GetSecondaryAxis()(result.Values).second = SecondaryNext;
						break;
				}
			}
				break;
			case AxisMode::Physical:
			{
				X(result.Values).first = PrimaryPrevious;
				X(result.Values).second = PrimaryNext;
				Y(result.Values).first = PrimaryPrevious;
				Z(result.Values).second = PrimaryNext;
			}
				break;
		}
		
		Z(result.Values).first = Back;
		Z(result.Values).second = Front;
		
		return result;
	}
}

#endif
