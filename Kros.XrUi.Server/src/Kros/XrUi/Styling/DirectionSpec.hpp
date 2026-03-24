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

#ifndef Kros_XrUi_Styling_DirectionSpec_hpp
#define Kros_XrUi_Styling_DirectionSpec_hpp

#include "AxisSpec.hpp"
#include "Direction.hpp"
#include "Flow.hpp"
#include "LinearDirectionSpec.hpp"

namespace Kros::XrUi::Styling
{
	//! \brief Represents a specification of an axis-aligned direction.
	class DirectionSpec
	{
		public:
			static const DirectionSpec Unspecified;
			
			static constexpr const Direction Left =		Direction::Left;
			static constexpr const Direction Right =	Direction::Right;
			static constexpr const Direction Down =		Direction::Down;
			static constexpr const Direction Up =		Direction::Up;
			static constexpr const Direction Back =		Direction::Back;
			static constexpr const Direction Front =	Direction::Front;
			
			static const DirectionSpec Previous;		//!< Backwards along which content is first placed (Left for English text).
			static const DirectionSpec Next;			//!< Forwards along which content is first placed (Right for English text).
			static const DirectionSpec PreviousLine;	//!< Backwards along which content arrays are first placed (Up for English text).
			static const DirectionSpec NextLine;		//!< Forwards along which content arrays are first placed (Down for English text).
			
			AxisSpec Axis;
			LinearDirectionSpec LinearDirection;
			
			constexpr DirectionSpec() = default;
			constexpr DirectionSpec(AxisSpec axis, LinearDirectionSpec linearDirection);
			constexpr DirectionSpec(Direction other);
			
			// TODO: Compute function for Stylesheet.
			
			constexpr Direction Compute(const Flow &flow) const;
	};
	
	constexpr DirectionSpec::DirectionSpec(AxisSpec axis, LinearDirectionSpec linearDirection) :
		Axis(axis),
		LinearDirection(linearDirection)
	{
	}
	
	constexpr const DirectionSpec DirectionSpec::Unspecified;
	constexpr const DirectionSpec DirectionSpec::Previous		{ AxisSpec::Primary,	LinearDirectionSpec::Backward };
	constexpr const DirectionSpec DirectionSpec::Next			{ AxisSpec::Primary,	LinearDirectionSpec::Forward };
	constexpr const DirectionSpec DirectionSpec::PreviousLine	{ AxisSpec::Secondary,	LinearDirectionSpec::Backward };
	constexpr const DirectionSpec DirectionSpec::NextLine		{ AxisSpec::Secondary,	LinearDirectionSpec::Forward };
	
	inline constexpr DirectionSpec::DirectionSpec(Direction other) :
		Axis(other.Axis),
		LinearDirection(other.LinearDirection)
	{
	}
	
	inline constexpr Direction DirectionSpec::Compute(const Flow &flow) const
	{
		const auto axis = Axis.Compute(flow);
		
		switch (axis)
		{
			case Axis::X:
				return Direction { axis, LinearDirection.Compute(flow.GetHorizontalLinearDirection()) };
			case Axis::Y:
				return Direction { axis, LinearDirection.Compute(flow.GetVerticalLinearDirection()) };
			case Axis::Z:
				return Direction { axis, LinearDirection.Compute(flow.GetDepthLinearDirection()) };
			default:
				throw std::logic_error("Invalid Axis Value");
		}
	}
}

#endif
