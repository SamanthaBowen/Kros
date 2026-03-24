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

#ifndef Kros_Utils_Math_Functions_hpp
#define Kros_Utils_Math_Functions_hpp

#include <optional>
#include <stdexcept>

namespace Kros::Utils::Math
{
	/*!
		\brief Retrieve the sign of a number.

		\return -1 if negative, 0 if zero, and 1 if positive.
	*/
	template <typename T>
	constexpr signed char sign(T val)
	{
		return (val > 0) - (val < 0);
	}

	/*!
		\brief Calculate the square of a value.

		\return val multiplied by itself.
	*/
	template <typename T>
	constexpr auto square(const T &val)
	{
		return val*val;
	}

	/*!
		\brief Divide an integer by another integer and round up in magnitude.

		If the dividend is a multiple of the divisor, the result will be the same as regular division,
		otherwise, the answer will be rounded up away from zero.

		\param num The numerator or dividend.
		\param den The denominator or divisor.
		\return The quotient, rounded up away from zero.
	*/
	template <typename T, typename U>
	constexpr auto divide_round_away_from_zero(T num, U den) ->
		decltype((num/den) + sign(num % den))
	{
		return (num/den) + sign(num % den);
	}

	template <typename T, typename U>
	constexpr auto try_divide_evenly(T num, U den) ->
		std::optional<decltype(num/den)>
	{
		if ((num % den) == 0)
			return num/den;
		else
			return std::nullopt;
	}

	template <typename T, typename U>
	constexpr auto divide_evenly(T num, U den) ->
		decltype(num/den)
	{
		if ((num % den) == 0)
			return num/den;
		else
			throw std::logic_error("Divisor does not evenly divide the dividend.");
	}

	//! \brief Round away from zero.
	template <typename T>
	constexpr auto round_away_from_zero(T value)
	{
		if (sign(value) < 0)
			return floor(value);
		else
			return ceil(value);
	}
}

#endif
