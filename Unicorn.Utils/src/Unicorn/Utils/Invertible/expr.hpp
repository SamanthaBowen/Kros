#ifndef Unicorn_Utils_Invertible_expr_hpp
#define Unicorn_Utils_Invertible_expr_hpp

#include "chain_ops.hpp"
#include "inverse.hpp"

namespace Unicorn::Utils
{
	template <typename T, typename Operator = identity>
	struct expr
	{
		T &reference;
		const Operator op;

		using result_type = decltype(op(reference));

		inline constexpr expr(T &reference, const Operator &op = Operator()) :
			reference(reference),
			op(op)
		{
		}

		inline constexpr operator result_type() const
		{
			return op(reference);
		}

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
