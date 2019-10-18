#ifndef Unicorn_Xr_Styling_LinearDirectionSpec_hpp
#define Unicorn_Xr_Styling_LinearDirectionSpec_hpp

#include <variant>

#include "Direction.hpp"

namespace Unicorn::Xr::Styling
{
	class LinearDirectionSpec
	{
		public:
			static const LinearDirectionSpec Unspecified;
			static constexpr LinearDirection Negative	= LinearDirection::Negative;
			static constexpr LinearDirection Positive	= LinearDirection::Positive;
			static const LinearDirectionSpec Backward;
			static const LinearDirectionSpec Forward;
			
			constexpr LinearDirectionSpec();
			constexpr LinearDirectionSpec(LinearDirection linearDirection);
			
			constexpr explicit operator LinearDirection() const;
			
			constexpr LinearDirection Compute(Direction baseDirection) const;
		private:
			enum class Value :
				int8_t
			{
				Unspecified	= 0,
				Negative	= (int8_t)LinearDirection::Negative,
				Positive	= (int8_t)LinearDirection::Positive,
				Backward	= -2,
				Forward		= 2,
			};
			
			constexpr LinearDirectionSpec(Value value);
			
			Value mValue;
	};
	
	inline constexpr LinearDirectionSpec::LinearDirectionSpec(Value value) :
		mValue(value)
	{
	}
	
	inline constexpr const LinearDirectionSpec LinearDirectionSpec::Unspecified =
		LinearDirectionSpec(LinearDirectionSpec::Value::Unspecified);
	
	inline constexpr const LinearDirectionSpec LinearDirectionSpec::Backward =
		LinearDirectionSpec(LinearDirectionSpec::Value::Backward);
	
	inline constexpr const LinearDirectionSpec LinearDirectionSpec::Forward =
		LinearDirectionSpec(LinearDirectionSpec::Value::Forward);
	
	inline constexpr LinearDirectionSpec::LinearDirectionSpec() :
		LinearDirectionSpec(Value::Unspecified)
	{
	}
	
	inline constexpr LinearDirectionSpec::LinearDirectionSpec(LinearDirection linearDirection) :
		mValue(Value(linearDirection))
	{
	}
	
	inline constexpr LinearDirectionSpec::operator LinearDirection() const
	{
		return LinearDirection(mValue);
	}
	
	inline constexpr LinearDirection LinearDirectionSpec::Compute(Direction baseDirection) const
	{
		switch (mValue)
		{
			case Value::Negative:
				return Negative;
			case Value::Positive:
				return Positive;
			case Value::Backward:
				return (LinearDirection)(-int8_t(baseDirection.LinearDirection));
			case Value::Forward:
			case Value::Unspecified:
				return baseDirection.LinearDirection;
		}
	}
}

#endif
