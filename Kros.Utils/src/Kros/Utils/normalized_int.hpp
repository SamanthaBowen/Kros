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

#ifndef Kros_Utils_normalized_int_hpp
#define Kros_Utils_normalized_int_hpp

#include <limits>
#include <type_traits>
#include <boost/numeric/conversion/cast.hpp>

namespace Kros::Utils
{
	template <typename T, typename Enable = void>
	class normalized_int;

	template <typename T>
	class normalized_int<T, std::enable_if_t<std::numeric_limits<T>::is_integer>>
	{
		public:
			constexpr static normalized_int<T> normalize(T prenormalized);

			constexpr normalized_int() = default;
			constexpr explicit normalized_int(double value);
			constexpr explicit normalized_int(float value);
			
			constexpr explicit operator double() const;
			constexpr explicit operator float() const;
		private:
			T mPrenormalized;

			constexpr explicit normalized_int(T prenormalized);
	};

	using normalized_uint8 = normalized_int<uint8_t>;

	template <typename T>
	inline constexpr normalized_int<T, std::enable_if_t<std::numeric_limits<T>::is_integer>>::normalized_int(T prenormalized) :
		mPrenormalized(prenormalized)
	{
	}

	template <typename T>
	inline constexpr normalized_int<T> normalized_int<T, std::enable_if_t<std::numeric_limits<T>::is_integer>>::normalize(T prenormalized)
	{
		return normalized_int<T>(prenormalized);
	}

	template <typename T>
	inline constexpr normalized_int<T, std::enable_if_t<std::numeric_limits<T>::is_integer>>::normalized_int(double value) :
		mPrenormalized
		(
			(value < 0) ?
				boost::numeric_cast<T>(-value * std::numeric_limits<T>::lowest()) :
				boost::numeric_cast<T>(value * std::numeric_limits<T>::max())
		)
	{
	}

	template <typename T>
	inline constexpr normalized_int<T, std::enable_if_t<std::numeric_limits<T>::is_integer>>::normalized_int(float value) :
		mPrenormalized
		(
			(value < 0) ?
				boost::numeric_cast<T>(-value * std::numeric_limits<T>::lowest()) :
				boost::numeric_cast<T>(value * std::numeric_limits<T>::max())
		)
	{
	}
	
	template <typename T>
	inline constexpr normalized_int<T, std::enable_if_t<std::numeric_limits<T>::is_integer>>::operator double() const
	{
		if (mPrenormalized < 0)
			return -double(mPrenormalized) / std::numeric_limits<T>::lowest();
		else
			return double(mPrenormalized) / std::numeric_limits<T>::max();
	}

	template <typename T>
	inline constexpr normalized_int<T, std::enable_if_t<std::numeric_limits<T>::is_integer>>::operator float() const
	{
		if (mPrenormalized < 0)
			return -float(mPrenormalized) / std::numeric_limits<T>::lowest();
		else
			return float(mPrenormalized) / std::numeric_limits<T>::max();
	}
}

#endif
