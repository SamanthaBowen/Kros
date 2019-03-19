#ifndef Unicorn_Utils_Invertible_inverse_hpp
#define Unicorn_Utils_Invertible_inverse_hpp

#include <array>
#include <functional>

#include "Operators.hpp"
#include "mapping.hpp"

namespace Unicorn::Utils
{
	inline constexpr identity inverse(identity op)
	{
		return op;
	}

	inline constexpr std::negate<void> inverse(std::negate<void> op)
	{
		return op;
	}

	// TODO: Logical Not

	template <typename Op0, typename Op1>
	inline constexpr auto inverse(detail::mutliop_impl<Op0, Op1> op)
	{
		return
			detail::mutliop_impl(inverse(op.op1), inverse(op.op0));
	}

	template <typename T>
	inline constexpr subtract<T> inverse(add<T> op)
	{
		return subtract(op.term);
	}

	template <typename T>
	inline constexpr add<T> inverse(subtract<T> op)
	{
		return add(op.subtrahend);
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

	template <typename Key, typename Value, size_t CasesCount>
	inline constexpr detail::mapping_impl<Value, Key, CasesCount> inverse(detail::mapping_impl<Key, Value, CasesCount> op)
	{
		std::array<std::pair<Value, Key>, CasesCount> cases;

		for (size_t i = 0; i < CasesCount; ++i)
			cases[i] = std::pair(op.cases[i].second, op.cases[i].first);

		return
			detail::mapping_impl<Value, Key, CasesCount>
			(
				cases
			);
	}
}

#endif
