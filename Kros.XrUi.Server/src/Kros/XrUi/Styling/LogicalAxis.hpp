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

#ifndef Kros_XrUi_Styling_LogicalAxis_hpp
#define Kros_XrUi_Styling_LogicalAxis_hpp

namespace Kros::XrUi::Styling
{
	namespace detail
	{
		enum class LogicalAxisValue :
			uint8_t
		{
			Primary		= 0,
			Secondary	= 1,
			Tertiary	= 2,
		};
	}
	
	class LogicalAxis
	{
		public:
			static const LogicalAxis Primary;	//!< The axis along which content is first placed (left to right for English text).
			static const LogicalAxis Secondary;	//!< The axis along which content arrays are placed (top to bottom for English text).
			static const LogicalAxis Tertiary;	//!< The Z axis.
			
			constexpr operator uint8_t() const;

			constexpr LogicalAxis GetComplimentaryAxis() const;
			constexpr Axis Compute(Orientation orientation) const;
		private:
			detail::LogicalAxisValue mValue;
			
			constexpr LogicalAxis(detail::LogicalAxisValue value);
	};

	inline constexpr LogicalAxis::LogicalAxis(detail::LogicalAxisValue value) :
		mValue(value)
	{
	}
	
	inline constexpr const LogicalAxis LogicalAxis::Primary(detail::LogicalAxisValue::Primary);
	inline constexpr const LogicalAxis LogicalAxis::Secondary(detail::LogicalAxisValue::Secondary);
	inline constexpr const LogicalAxis LogicalAxis::Tertiary(detail::LogicalAxisValue::Tertiary);
	
	inline constexpr LogicalAxis::operator uint8_t() const
	{
		return uint8_t(mValue);
	}

	inline constexpr LogicalAxis LogicalAxis::GetComplimentaryAxis() const
	{
		switch (*this)
		{
			case Primary:
				return Secondary;
			case Secondary:
				return Primary;
			case Tertiary:
				throw std::invalid_argument("The Tertiary/Z axis does not have a complimentary axis.");
		}

		throw std::logic_error("Invalid Axis Value");
	}

	inline constexpr Axis LogicalAxis::Compute(Orientation orientation) const
	{
		switch (orientation)
		{
			case Orientation::Horizontal:
			{
				switch (*this)
				{
					case Primary:
						return Axis::X;
					case Secondary:
						return Axis::Y;
					case Tertiary:
						return Axis::Z;
				}
			}
				break;
			case Orientation::Vertical:
			{
				switch (*this)
				{
					case Primary:
						return Axis::Y;
					case Secondary:
						return Axis::X;
					case Tertiary:
						return Axis::Z;
				}
			}
				break;	
		}

		throw std::logic_error("Invalid Enum Value");
	}
}

#endif
