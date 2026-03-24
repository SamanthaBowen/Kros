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

#ifndef Kros_XrUi_Styling_Orientation_hpp
#define Kros_XrUi_Styling_Orientation_hpp

#include <optional>

namespace Kros::XrUi::Styling
{
	//! \brief The orientation along which content flow occurs.
	enum class Orientation :
		int8_t
	{
		Horizontal	= 0,	//!< Content (such as text), is horizontal.
		Vertical	= 1,	//!< Content (such as text), is vertical.
	};
	
	class OrientationSpec
	{
		public:
			static const OrientationSpec Unspecified;
			static constexpr Orientation Horizontal	= Orientation::Horizontal;
			static constexpr Orientation Vertical	= Orientation::Vertical;
			// TODO: Where is Primary and Secondary?
			
			constexpr OrientationSpec();
			constexpr OrientationSpec(Orientation orientation);
			
			constexpr explicit operator Orientation() const;
			
			constexpr bool operator ==(const OrientationSpec &rhs) const;
			constexpr bool operator !=(const OrientationSpec &rhs) const;
			
			constexpr bool GetIsFullySpecified() const;
			constexpr OrientationSpec GetCascaded(OrientationSpec upper) const;
			constexpr void Cascade(OrientationSpec upper);
			constexpr Orientation Compute(std::optional<Orientation> parent) const;
		private:
			enum class Value :
				int8_t
			{
				Unspecified	= -1,
				Horizontal	= (int8_t)Orientation::Horizontal,
				Vertical	= (int8_t)Orientation::Vertical,
			};
			
			Value mValue;
			
			constexpr OrientationSpec(Value value);
	};
	
	inline constexpr OrientationSpec::OrientationSpec() :
		OrientationSpec(Value::Unspecified)
	{
	}
	
	inline constexpr OrientationSpec::OrientationSpec(Value value) :
		mValue(value)
	{
	}
	
	inline constexpr const OrientationSpec OrientationSpec::Unspecified;
	
	inline constexpr OrientationSpec::OrientationSpec(Orientation orientation) :
		mValue(Value(orientation))
	{
	}
	
	inline constexpr OrientationSpec::operator Orientation() const
	{
		return Orientation(mValue);
	}
	
	inline constexpr bool OrientationSpec::operator ==(const OrientationSpec &rhs) const
	{
		return mValue == rhs.mValue;
	}
	
	inline constexpr bool OrientationSpec::operator !=(const OrientationSpec &rhs) const
	{
		return mValue != rhs.mValue;
	}
	
	inline constexpr bool OrientationSpec::GetIsFullySpecified() const
	{
		return *this != Unspecified;
	}
	
	inline constexpr OrientationSpec OrientationSpec::GetCascaded(OrientationSpec upper) const
	{
		switch (mValue)
		{
			case Value::Unspecified:
				return upper;
			default:
				return *this;
		}
	}

	inline constexpr void OrientationSpec::Cascade(OrientationSpec upper)
	{
		switch (mValue)
		{
			case Value::Unspecified:
				*this = upper;
			default:
				; // Do nothing.
		}
	}
	
	inline constexpr Orientation OrientationSpec::Compute(std::optional<Orientation> parent) const
	{
		switch (mValue)
		{
			case Value::Unspecified:
				return parent.value();
			case Value::Horizontal:
				return Orientation::Horizontal;
			case Value::Vertical:
				return Orientation::Vertical;
		}
	}
}

#endif
