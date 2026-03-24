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

#ifndef Kros_Utils_Invertible_expr_hpp
#define Kros_Utils_Invertible_expr_hpp

#include "chain_ops.hpp"
#include "inverse.hpp"

namespace Kros::Utils
{
	/*!
		\brief An expression that can be modified, which indirectly modifies the wrapped reference.

		This holds a reference and an invertible operation. This allows assigning values to an expression.

		For example, the code `expr(x) + 5 = 15` will set `x` to `10`.
	*/
	template <typename T, typename Operator = identity>
	struct expr
	{
		T &reference;
		const Operator op;

		using result_type = decltype(op(reference));

		/*!
			\brief Construct an expression of the form `op(reference)`.
		*/
		inline constexpr expr(T &reference, const Operator &op = Operator()) :
			reference(reference),
			op(op)
		{
		}

		/*!
			\brief Implicit cast to the result type, which evaluates the result of the expression.
		*/
		inline constexpr operator result_type() const
		{
			return op(reference);
		}

		/*!
			\brief Modify the referred value such that this expression equals rhs.
		*/
		template <typename R>
		inline constexpr expr &operator =(R &&rhs)
		{
			reference = inverse(op)(std::forward<R>(rhs));
			return *this;
		}
	};

	template <typename T>
	struct expr<T, identity>
	{
		T &reference;
		inline constexpr static const identity op {};

		using result_type = T;

		inline constexpr expr(T &reference, identity op = identity()) :
			reference(reference)
		{
		}

		inline constexpr operator result_type() const
		{
			return reference;
		}

		template <typename R>
		inline constexpr expr &operator =(R &&rhs)
		{
			reference = std::forward<R>(rhs);
		}
	};

	template <typename T, typename Op>
	expr(T &reference, const Op &op) -> expr<T, Op>;

	template <typename T>
	expr(T &reference) -> expr<T, identity>;

	/*!
		\brief Produce expression from adding an expression and a constant.
	*/
	template <typename T, typename Op, typename R>
	inline constexpr auto operator +(const expr<T, Op> &e, R &&rhs)
	{
		return
			expr
			(
				e.reference,
				chain_ops(e.op, add(std::forward<R>(rhs)))
			);
	}

	/*!
		\brief Produce expression from adding a constant and an expression.
	*/
	template <typename T, typename Op, typename L>
	inline constexpr auto operator +(L &&lhs, const expr<T, Op> &e)
	{
		return
			expr
			(
				e.reference,
				chain_ops(e.op, reverse_add(std::forward<L>(lhs)))
			);
	}

	/*!
		\brief Produce expression from subtracting a constant from an expression.
	*/
	template <typename T, typename Op, typename R>
	inline constexpr auto operator -(const expr<T, Op> &e, R &&rhs)
	{
		return
			expr
			(
				e.reference,
				chain_ops(e.op, subtract(std::forward<R>(rhs)))
			);
	}

	/*!
		\brief Produce expression from subtracting an expression from a constant.
	*/
	template <typename T, typename Op, typename L>
	inline constexpr auto operator -(L &&lhs, const expr<T, Op> &e)
	{
		return
			expr
			(
				e.reference,
				chain_ops(e.op, reverse_subtract(std::forward<L>(lhs)))
			);
	}

	/*!
		\brief Produce expression from negating an expression.
	*/
	template <typename T, typename Op>
	inline constexpr auto operator -(const expr<T, Op> &e)
	{
		return
			expr
			(
				e.reference,
				chain_ops(e.op, std::negate())
			);
	}

	/*!
		\brief Produce expression from multiplying an expression and a constant.
	*/
	template <typename T, typename Op, typename R>
	inline constexpr auto operator *(const expr<T, Op> &e, R &&rhs)
	{
		return
			expr
			(
				e.reference,
				chain_ops(e.op, mutliply(std::forward<R>(rhs)))
			);
	}

	/*!
		\brief Produce expression from multiplying a constant and an expression.
	*/
	template <typename T, typename Op, typename L>
	inline constexpr auto operator *(L &&lhs, const expr<T, Op> &e)
	{
		return
			expr
			(
				e.reference,
				chain_ops(e.op, reverse_multiply(std::forward<L>(lhs)))
			);
	}

	/*!
		\brief Produce expression from dividing an expression by a constant.
	*/
	template <typename T, typename Op, typename R>
	inline constexpr auto operator /(const expr<T, Op> &e, R &&rhs)
	{
		return
			expr
			(
				e.reference,
				chain_ops(e.op, divide(std::forward<R>(rhs)))
			);
	}
}

#include "detail/switch.hpp"

#endif
