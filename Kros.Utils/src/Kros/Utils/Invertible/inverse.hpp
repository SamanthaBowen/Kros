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

#ifndef Kros_Utils_Invertible_inverse_hpp
#define Kros_Utils_Invertible_inverse_hpp

#include <array>
#include <functional>
#include <vector>

#include "Kros/Utils/Plusplus.hpp"

#include "Operators.hpp"
#include "mapping.hpp"

namespace Kros::Utils
{
	/*!
		\brief Get the inverse of the function object.

		\returns The inverse of the identity operator, which is also the identity operator.
	*/
	inline constexpr identity inverse(identity op)
	{
		return op;
	}

	/*!
		\brief Get the inverse of the function object.

		\returns The inverse of the negate operator, which is also the negate operator.
	*/
	inline constexpr std::negate<void> inverse(std::negate<void> op)
	{
		return op;
	}

	/*!
		\brief Get the inverse of the function object.

		\returns The inverse of the logical not operator, which is also the logical not operator.
	*/
	inline constexpr std::logical_not<void> inverse(std::logical_not<void> op)
	{
		return op;
	}

	/*!
		\brief Get the inverse of the function object.

		\returns The inverse of the operator.
	*/
	template <typename Op0, typename Op1>
	inline constexpr auto inverse(detail::mutliop_impl<Op0, Op1> op)
	{
		return
			detail::mutliop_impl(inverse(op.op1), inverse(op.op0));
	}

	/*!
		\brief Get the inverse of the function object.

		\returns The inverse of the add with a term, which is subtract with a subtrahend equal to the term.
	*/
	template <typename T>
	inline constexpr subtract<T> inverse(add<T> op)
	{
		return subtract(op.term);
	}

	/*!
		\brief Get the inverse of the function object.

		\returns The inverse of the subtract with a subtrahend, which is add with a term equal to the subtrahend.
	*/
	template <typename T>
	inline constexpr add<T> inverse(subtract<T> op)
	{
		return add(op.subtrahend);
	}

	/*!
		\brief Get the inverse of the function object.

		\returns The inverse of the multiply with a factor, which is divide with a divisor equal to the factor.
	*/
	template <typename T>
	inline constexpr auto inverse(multiply<T> op)
	{
		return divide(op.factor);
	}

	/*!
		\brief Get the inverse of the function object.

		\returns The inverse of the divide with a divisor, which is multiply with a factor equal to the divisor.
	*/
	template <typename T>
	inline constexpr auto inverse(divide<T> op)
	{
		return multiply(op.divisor);
	}

	template <typename T>
	inline constexpr reverse_add<T> inverse(reverse_add<T> op)
	{
		return reverse_add(-op.term);
	}

	template <typename T>
	inline constexpr reverse_subtract<T> inverse(reverse_subtract<T> op)
	{
		return reverse_subtract(op.minuend);
	}

	template <typename T>
	inline constexpr auto inverse(reverse_multiply<T> op)
	{
		return divide(op.factor);
	}

	template <typename Key, typename Value, size_t CasesCount>
	inline constexpr detail::mapping_impl<Value, Key, CasesCount> inverse(detail::mapping_impl<Key, Value, CasesCount> op)
	{
		std::vector<std::pair<Value, Key>> cases;
		cases.reserve(CasesCount);

		for (size_t i = 0; i < CasesCount; ++i)
			cases.emplace_back(op.cases[i].second, op.cases[i].first);

		return
			detail::mapping_impl<Value, Key, CasesCount>
			(
				as_array<CasesCount>(cases.data())
			);
	}
}

#endif
