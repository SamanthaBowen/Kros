#ifndef Unicorn_Utils_Invertible_Operators_hpp
#define Unicorn_Utils_Invertible_Operators_hpp

namespace Unicorn::Utils
{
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
