#ifndef Kros_Core_Symbolic_detail_Set_hpp
#define Kros_Core_Symbolic_detail_Set_hpp

#include <set>

namespace Kros::Core
{
	class Object;
}

namespace Kros::Core::detail
{
	template <typename T = void>
	struct arbitrary_less
	{
		constexpr bool operator ()(const T& lhs, const T& rhs) const
		{
			return lhs.arbitrary_compare(rhs) < 0;
		}
	};

	template <>
	struct arbitrary_less<void>
	{
		template <typename T, typename U>
		constexpr bool operator ()(T&& lhs, U&& rhs) const
		{
			return std::forward<T>(lhs).arbitrary_compare(std::forward<U>(rhs)) < 0;
		}
	};

	template <typename Key = Object>
	using Set = std::set<Key, arbitrary_less<Object>>;

	template <typename Key = Object>
	using Multiset = std::multiset<Key, arbitrary_less<Object>>;
}

#endif
