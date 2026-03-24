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

#ifndef Kros_Utils_Invertible_Operators_hpp
#define Kros_Utils_Invertible_Operators_hpp

namespace Kros::Utils
{
	/*!
		\brief An identity function object that just returns the argument.
	*/
	struct identity
	{
		inline constexpr identity()
		{
		}

		template <typename T>
		inline constexpr T &&operator()(T &&obj) const
		{
			return std::forward<T>(obj);
		}
	};

	/*!
		\brief A function object that adds a captured term to the argument.

		Unlike std::plus, this is a unary operation that has the second term captured in the function object.

		\tparam T The term's type.
	*/
	template <typename T>
	struct add
	{
		const T term;

		inline constexpr add(T term) :
			term(term)
		{
		}

		template <typename L>
		inline constexpr auto operator()(L &&lhs) const
		{
			return std::forward<L>(lhs) + term;
		}
	};

	/*!
		\brief A function object that subtracts a captured subtrahend from the argument.

		Unlike std::minus, this is a unary operation that has the subtrahend captured in the function object.

		\tparam T The subtrahend's type.
	*/
	template <typename T>
	struct subtract
	{
		const T subtrahend;

		inline constexpr subtract(T subtrahend) :
		subtrahend(subtrahend)
		{
		}

		template <typename L>
		inline constexpr auto operator()(L &&lhs) const
		{
			return std::forward<L>(lhs) - subtrahend;
		}
	};

	/*!
		\brief A function object that multiplies the argument by a captured factor.

		Unlike std::multiplies, this is a unary operation that has the second factor captured in the function object.

		\tparam T The factor's type.
	*/
	template <typename T>
	struct multiply
	{
		const T factor;

		inline constexpr multiply(T factor) :
			factor(factor)
		{
		}

		template <typename L>
		inline constexpr auto operator()(L &&lhs) const
		{
			return std::forward<L>(lhs) * factor;
		}
	};

	/*!
		\brief A function object that divides the argument by a captured divisor.

		Unlike std::divides, this is a unary operation that has the factor captured in the function object.

		\tparam T The factor's type.
	*/
	template <typename T>
	struct divide
	{
		const T divisor;

		inline constexpr divide(T divisor) :
			divisor(divisor)
		{
		}

		template <typename L>
		inline constexpr auto operator()(L &&lhs) const
		{
			return std::forward<L>(lhs) / divisor;
		}
	};


	/*!
		\brief A function object that adds the argument to the captured term.

		Unlike std::plus, this is a unary operation that has the first term captured in the function object.

		For simple types like integers, this will have identical behaviour to add's.

		\tparam T The term's type.
	*/
	template <typename T>
	struct reverse_add
	{
		const T term;

		inline constexpr reverse_add(T term) :
			term(term)
		{
		}

		template <typename R>
		inline constexpr auto operator()(R &&rhs) const
		{
			return term + std::forward<R>(rhs);
		}
	};

	/*!
		\brief A function object that subtracts the argument from a captured minuend.

		Unlike std::minus, this is a unary operation that has the subtrahend minuend in the function object.

		\tparam T The minuend's type.
	*/
	template <typename T>
	struct reverse_subtract
	{
		const T minuend;

		inline constexpr reverse_subtract(T minuend) :
			minuend(minuend)
		{
		}

		template <typename R>
		inline constexpr auto operator()(R &&rhs) const
		{
			return minuend - std::forward<R>(rhs);
		}
	};

	/*!
		\brief A function object that multiplies a captured factor by the argument.

		Unlike std::multiplies, this is a unary operation that has the first factor captured in the function object.

		For simple types like integers, this will have identical behaviour to multiply's.

		\tparam T The factor's type.
	*/
	template <typename T>
	struct reverse_multiply
	{
		const T factor;

		inline constexpr reverse_multiply(T factor) :
			factor(factor)
		{
		}

		template <typename R>
		inline constexpr auto operator()(R &&rhs) const
		{
			return factor * std::forward<R>(rhs);
		}
	};

	// TODO: logical_and, logical_or; but they are not reversible in half of cases

	template <typename T>
	add(T term) -> add<T>;

	template <typename T>
	subtract(T term) -> subtract<T>;

	template <typename T>
	multiply(T factor) -> multiply<T>;

	template <typename T>
	divide(T divisor) -> divide<T>;

	template <typename T>
	reverse_add(T term) -> reverse_add<T>;

	template <typename T>
	reverse_subtract(T term) -> reverse_subtract<T>;

	template <typename T>
	reverse_multiply(T factor) -> reverse_multiply<T>;

	namespace detail
	{
		template <typename Op0, typename Op1>
		struct mutliop_impl
		{
			const Op0 op0;
			const Op1 op1;

			inline constexpr mutliop_impl(const Op0 &op0, const Op1 &op1) :
				op0(op0),
				op1(op1)
			{
			}

			template <typename T>
			inline constexpr auto operator()(T &&obj) const
			{
				return op1(op0(std::forward<T>(obj)));
			}
		};

		template <typename Op0, typename Op1>
		mutliop_impl(const Op0 &op0, const Op1 &op1) -> mutliop_impl<Op0, Op1>;
	}
}

#endif
