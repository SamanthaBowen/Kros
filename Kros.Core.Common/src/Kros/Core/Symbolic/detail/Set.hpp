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
