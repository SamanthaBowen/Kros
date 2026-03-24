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

#ifndef Kros_XrUi_Styling_LinearDirectionSpec_hpp
#define Kros_XrUi_Styling_LinearDirectionSpec_hpp

#include <variant>

#include "LinearDirection.hpp"

namespace Kros::XrUi::Styling
{
	class LinearDirectionSpec
	{
		public:
			static const LinearDirectionSpec Unspecified;
			static constexpr LinearDirection Negative	= LinearDirection::Negative;
			static constexpr LinearDirection Positive	= LinearDirection::Positive;
			static const LinearDirectionSpec Backward;	//!< Opposite of the axis' direction according to the Flow.
			static const LinearDirectionSpec Forward;	//!< In the axis' direction according to the Flow.
			
			constexpr LinearDirectionSpec();
			constexpr LinearDirectionSpec(LinearDirection linearDirection);
			
			constexpr explicit operator LinearDirection() const;
			
			constexpr LinearDirection Compute(LinearDirection baseDirection) const;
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
	
	inline constexpr LinearDirection LinearDirectionSpec::Compute(LinearDirection baseDirection) const
	{
		switch (mValue)
		{
			case Value::Negative:
				return Negative;
			case Value::Positive:
				return Positive;
			case Value::Backward:
				return (LinearDirection)(-int8_t(baseDirection));
			case Value::Forward:
			case Value::Unspecified:
				return baseDirection;
		}
	}
}

#endif
