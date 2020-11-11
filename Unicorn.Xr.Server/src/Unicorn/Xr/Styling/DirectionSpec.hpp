#ifndef Unicorn_Xr_Styling_DirectionSpec_hpp
#define Unicorn_Xr_Styling_DirectionSpec_hpp

#include "AxisSpec.hpp"
#include "Direction.hpp"
#include "Flow.hpp"
#include "LinearDirectionSpec.hpp"

namespace Unicorn::Xr::Styling
{
	/*!
		\brief Represents a specification of an axis-aligned direction.
	*/
	class DirectionSpec
	{
		public:
			static const DirectionSpec Unspecified;
			
			static constexpr const Direction Left = Direction::Left;
			static constexpr const Direction Right = Direction::Right;
			static constexpr const Direction Down = Direction::Down;
			static constexpr const Direction Up = Direction::Up;
			static constexpr const Direction Back = Direction::Back;
			static constexpr const Direction Front = Direction::Front;
			
			static const DirectionSpec Previous;
			static const DirectionSpec Next;
			static const DirectionSpec PreviousLine;
			static const DirectionSpec NextLine;
			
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
