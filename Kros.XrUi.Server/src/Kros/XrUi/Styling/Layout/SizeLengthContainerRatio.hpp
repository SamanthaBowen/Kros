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

#ifndef Kros_XrUi_Styling_Layout_SizeLengthContainerRatio_hpp
#define Kros_XrUi_Styling_Layout_SizeLengthContainerRatio_hpp

namespace Kros::XrUi::Styling
{
	struct SizeLengthContainerRatio;

	template <typename L>
	constexpr SizeLengthContainerRatio operator *(L lhs, SizeLengthContainerRatio rhs);
	
	struct SizeLengthContainerRatio
	{
		public:
			double Value;

			constexpr SizeLengthContainerRatio(const SizeLengthContainerRatio &other) = default;
			constexpr explicit SizeLengthContainerRatio(double value);

			constexpr operator double() const;

			constexpr bool operator ==(const SizeLengthContainerRatio &rhs) const;
			constexpr bool operator !=(const SizeLengthContainerRatio &rhs) const;
			constexpr SizeLengthContainerRatio &operator =(const SizeLengthContainerRatio &rhs) = default;

			size_t hash_code() const;
	};

	inline constexpr SizeLengthContainerRatio::SizeLengthContainerRatio(double value) :
		Value(value)
	{
	}

	template <typename L>
	inline constexpr SizeLengthContainerRatio operator *(L lhs, SizeLengthContainerRatio rhs)
	{
		return SizeLengthContainerRatio(lhs * rhs.Value);
	}

	inline constexpr SizeLengthContainerRatio::operator double() const
	{
		return Value;
	}

	inline constexpr bool SizeLengthContainerRatio::operator ==(const SizeLengthContainerRatio &rhs) const
	{
		return Value == rhs.Value;
	}

	inline constexpr bool SizeLengthContainerRatio::operator !=(const SizeLengthContainerRatio &rhs) const
	{
		return Value != rhs.Value;
	}

	inline size_t SizeLengthContainerRatio::hash_code() const
	{
		return std::hash<decltype(Value)>()(Value);
	}
}

#endif
