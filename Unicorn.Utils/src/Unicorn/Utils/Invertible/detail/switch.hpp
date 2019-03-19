#ifndef Unicorn_Utils_Invertible_detail_switch_hpp
#define Unicorn_Utils_Invertible_detail_switch_hpp

#include <utility>
#include <boost/phoenix/statement/switch.hpp>

#include "../expr.hpp"

namespace Unicorn::Utils
{
	// This is similar to boost::phoenix's switch_ interface.

	namespace detail
	{
		template <auto Key, auto Value>
		struct case_
		{
			inline constexpr case_()
			{
			}

			inline constexpr auto to_pair() const
			{
				return std::pair(Key, Value);
			}
		};

		template <typename T, typename Op>
		struct switch_
		{
			expr<T, Op> expression;

			inline constexpr switch_(const expr<T, Op> &expression) :
				expression(expression)
			{
			}

			template <typename... Cases>
			inline constexpr auto operator()(Cases&&... cases)
			{
				return
					expr
					(
						expression.reference,
						chain_ops(expression.op, mapping(cases.to_pair()...))
					);
			}
		};
	}

	template <typename T, typename Op>
	detail::switch_<T, Op> switch_(const expr<T, Op> &expression)
	{
		return detail::switch_<T, Op>(expression);
	}

	template <auto Key, auto Value>
	auto case_()
	{
		return detail::case_<Key, Value>();
	}
}

#endif
