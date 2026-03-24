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

#ifndef Kros_XrUi_Layout_BoxThicknessSpec_hpp
#define Kros_XrUi_Layout_BoxThicknessSpec_hpp

#include "Kros/XrUi/Geometry/BoxThickness.hpp"
#include "Kros/XrUi/Geometry/Quantities.hpp"

#include "Flow.hpp"

namespace Kros::XrUi::Layout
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
			boxThickness.Left, boxThickness.Right,
			boxThickness.Bottom, boxThickness.Top,
			boxThickness.Front, boxThickness.Back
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
		
		switch (flow.Orientation)
		{
			case Orientation::Horizontal:
			{
				switch (flow.PrimaryLinearDirection)
				{
					case LinearDirection::Decreasing:
						result.Left = PrimaryNext;
						result.Right = PrimaryPrevious;
						break;
					case LinearDirection::Increasing:
						result.Left = PrimaryPrevious;
						result.Right = PrimaryNext;
						break;
					default:
						throw std::logic_error("Incomplete Flow");
				}

				switch (flow.SecondaryLinearDirection)
				{
					case LinearDirection::Decreasing:
						result.Bottom = SecondaryNext;
						result.Top = SecondaryPrevious;
						break;
					case LinearDirection::Increasing:
						result.Bottom = SecondaryPrevious;
						result.Top = SecondaryNext;
						break;
					default:
						throw std::logic_error("Incomplete Flow");
				}
			}
				break;
			case Orientation::Vertical:
			{
				switch (flow.SecondaryLinearDirection)
				{
					case LinearDirection::Decreasing:
						result.Left = SecondaryNext;
						result.Right = SecondaryPrevious;
						break;
					case LinearDirection::Increasing:
						result.Left = SecondaryPrevious;
						result.Right = SecondaryNext;
						break;
					default:
						throw std::logic_error("Incomplete Flow");
				}

				switch (flow.PrimaryLinearDirection)
				{
					case LinearDirection::Decreasing:
						result.Bottom = PrimaryNext;
						result.Top = PrimaryPrevious;
						break;
					case LinearDirection::Increasing:
						result.Bottom = PrimaryPrevious;
						result.Top = PrimaryNext;
						break;
					default:
						throw std::logic_error("Incomplete Flow");
				}
			}
				break;
			default:
				throw std::logic_error("Incomplete Flow");
		}

		result.Back = Back;
		result.Front = Front;
		
		return result;
	}
}

#endif
