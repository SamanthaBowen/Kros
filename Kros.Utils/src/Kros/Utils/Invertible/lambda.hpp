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

#ifndef Kros_Utils_Invertible_lambda_hpp
#define Kros_Utils_Invertible_lambda_hpp

#include "chain_ops.hpp"
#include "inverse.hpp"

namespace Kros::Utils
{
	namespace detail
	{
		/*
		template <typename Op>
		struct invertible_operation_wrapper
		{
			Op operation;

			inline constexpr invertible_operation_wrapper(const Op &op) :
				operation(op)
			{
			}

			template <typename... Args>
			inline constexpr auto operator()(Args&&... args)
			{
				return operation(std::forward<Args>(args)...);
			}

			inline constexpr auto inverse()
			{
				return inverse(operation);
			}
		};

		template <typename Op>
		invertible_operation_wrapper(const Op &op) -> invertible_operation_wrapper<Op>;
		*/

		template <typename Op, typename Enabled = void>
		struct is_invertible_operation
		{
			static constexpr bool value = false;
		};

		template <typename Op>
		struct is_invertible_operation
		<
			Op,
			std::void_t
			<
				decltype(inverse(std::declval<Op>()))
			>
		>
		{
			static constexpr bool value = true;
		};

		template <typename Op>
		constexpr bool is_invertible_operation_v = is_invertible_operation<Op>::value;
	}

	inline constexpr identity _x { identity() };

	template <typename Op, typename R>
	inline constexpr auto operator +(Op &&lambda, R &&rhs) ->
		std::enable_if_t
		<
			detail::is_invertible_operation_v<Op> and !detail::is_invertible_operation_v<R>,
			decltype(chain_ops(std::forward<Op>(lambda), add(std::forward<R>(rhs))))
		>
	{
		return chain_ops(std::forward<Op>(lambda), add(std::forward<R>(rhs)));
	}

	template <typename Op, typename L>
	inline constexpr auto operator +(L &&lhs, Op &&lambda) ->
		std::enable_if_t
		<
			detail::is_invertible_operation_v<Op> and !detail::is_invertible_operation_v<L>,
			decltype(chain_ops(std::forward<Op>(lambda), reverse_add(std::forward<L>(lhs))))
		>
	{
		return chain_ops(std::forward<Op>(lambda), reverse_add(std::forward<L>(lhs)));
	}

	template <typename Op, typename R>
	inline constexpr auto operator -(Op &&lambda, R &&rhs) ->
		std::enable_if_t
		<
			detail::is_invertible_operation_v<Op> and !detail::is_invertible_operation_v<R>,
			decltype(chain_ops(std::forward<Op>(lambda), subtract(std::forward<R>(rhs))))
		>
	{
		return chain_ops(std::forward<Op>(lambda), subtract(std::forward<R>(rhs)));
	}

	template <typename Op, typename L>
	inline constexpr auto operator -(L &&lhs, Op &&lambda) ->
		std::enable_if_t
		<
			detail::is_invertible_operation_v<Op> and !detail::is_invertible_operation_v<L>,
			decltype(chain_ops(std::forward<Op>(lambda), reverse_subtract(std::forward<L>(lhs))))
		>
	{
		return chain_ops(std::forward<Op>(lambda), reverse_subtract(std::forward<L>(lhs)));
	}

	template <typename Op>
	inline constexpr auto operator -(Op &&lambda) ->
		std::enable_if_t
		<
			detail::is_invertible_operation_v<Op>,
			decltype(chain_ops(std::forward<Op>(lambda), std::negate()))
		>
	{
		return chain_ops(std::forward<Op>(lambda), std::negate());
	}

	template <typename Op, typename R>
	inline constexpr auto operator *(Op &&lambda, R &&rhs) ->
		std::enable_if_t
		<
			detail::is_invertible_operation_v<Op> and !detail::is_invertible_operation_v<R>,
			decltype(chain_ops(std::forward<Op>(lambda), multiply(std::forward<R>(rhs))))
		>
	{
		return chain_ops(std::forward<Op>(lambda), multiply(std::forward<R>(rhs)));
	}

	template <typename Op, typename L>
	inline constexpr auto operator *(L &&lhs, Op &&lambda) ->
		std::enable_if_t
		<
			detail::is_invertible_operation_v<Op> and !detail::is_invertible_operation_v<L>,
			decltype(chain_ops(std::forward<Op>(lambda), reverse_multiply(std::forward<L>(lhs))))
		>
	{
		return chain_ops(std::forward<Op>(lambda), reverse_multiply(std::forward<L>(lhs)));
	}

	template <typename Op, typename R>
	inline constexpr auto operator /(Op &&lambda, R &&rhs) ->
		std::enable_if_t
		<
			detail::is_invertible_operation_v<Op> and !detail::is_invertible_operation_v<R>,
			decltype(chain_ops(std::forward<Op>(lambda), divide(std::forward<R>(rhs))))
		>
	{
		return chain_ops(std::forward<Op>(lambda), divide(std::forward<R>(rhs)));
	}
}

#include "detail/switch.hpp"

#endif
