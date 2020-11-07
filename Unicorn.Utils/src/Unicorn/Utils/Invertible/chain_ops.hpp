#ifndef Unicorn_Utils_Invertible_chain_ops_hpp
#define Unicorn_Utils_Invertible_chain_ops_hpp

#include "Operators.hpp"

namespace Unicorn::Utils
{
	/*!
		\brief Gets the function object that applies the given functions in order from first to last.

		\returns The identity operation.
	*/
	inline constexpr identity chain_ops()
	{
		return identity();
	}

	/*!
		\brief Gets the function object that applies the given functions in order from first to last.

		\returns The given operation.
	*/
	template <typename Op>
	inline constexpr Op chain_ops(const Op &op)
	{
		return op;
	}

	/*!
		\brief Gets the function object that applies the given functions in order from first to last.

		\returns The chaining of an operation and the identity operation, which is just the first operation.
	*/
	template <typename Op>
	inline constexpr Op chain_ops(const Op &op0, identity op1)
	{
		return op0;
	}

	/*!
		\brief Gets the function object that applies the given functions in order from first to last.

		\returns The chaining of the identity operation and an operation, which is just the second operation.
	*/
	template <typename Op>
	inline constexpr Op chain_ops(identity op0, const Op &op1)
	{
		return op1;
	}

	/*!
		\brief Gets the function object that applies the given functions in order from first to last.

		\returns The chaining of two operations.
	*/
	template <typename Op0, typename Op1>
	inline constexpr auto chain_ops(const Op0 &op0, const Op1 &op1)
	{
		return detail::mutliop_impl(op0, op1);
	}

	/*!
		\brief Gets the function object that applies the given functions in order from first to last.

		\returns The chaining of several operations.
	*/
	template <typename Op0, typename Op1, typename... OpsRemaining>
	inline constexpr auto chain_ops(const Op0 &op0, const Op1 &op1, const OpsRemaining&... opsRemaing)
	{
		return chain_ops(chain_ops(op0, op1), opsRemaing...);
	}
}

#endif
