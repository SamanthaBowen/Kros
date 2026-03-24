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

#ifndef Kros_Utils_Hash_hasher_hpp
#define Kros_Utils_Hash_hasher_hpp

#include <functional>
#include <iterator>
#include <tuple>

#include "is_hashable.hpp"

namespace Kros::Utils
{
	/*!
		\brief A hasher that utilizes std::hash, argument-dependent lookup hash_value, collection_hash, and its own implementations for std::pair.

		\tparam T The type of the hashed object.
	*/
	template <typename T, typename Enable = void>
	struct hasher;

	template <typename... TArgs>
	constexpr std::size_t combined_hash(TArgs&&... args);

	template <typename T, class ItemHasher = Utils::hasher<std::remove_cv_t< std::remove_reference_t<decltype(*std::declval<T>().begin())> >>>
	std::size_t collection_hash(T &&arg);
	
	// partial specialization for objects that are C++ Standard hashable
	template <typename T>
	struct hasher<T, std::enable_if_t<is_std_hashable_v<T>>>
	{
		size_t operator()(const T &obj) const
		{
			return std::hash<T>()(obj);
		}
	};

	// partial specialization for objects that are not C++ Standard hashable but *are* Boost hashable.
	template <typename T>
	struct hasher<T, std::enable_if_t<!is_std_hashable_v<T> and is_boost_hashable_v<T>>>
	{
		size_t operator()(const T &obj) const
		{
			return hash_value(obj);
		}
	};

	template <typename T>
	struct hasher<T, std::enable_if_t<!is_std_hashable_v<T> and !is_boost_hashable_v<T> and has_hash_code_member_func_v<T>>>
	{
		size_t operator()(const T &obj) const
		{
			return obj.hash_code();
		}
	};

	template <typename T0, typename T1>
	struct hasher<std::pair<T0, T1>>
	{
		size_t operator()(const std::pair<T0, T1> &obj) const
		{
			return combined_hash(obj.first, obj.second);
		}
	};

	namespace detail
	{
		template <typename... T, size_t... I>
		size_t tuple_hash(const std::tuple<T...> &obj, std::index_sequence<I...>)
		{
			return combined_hash(std::get<I>(obj)...);
		}
	}

	template <typename... T>
	struct hasher<std::tuple<T...>>
	{
		size_t operator()(const std::tuple<T...> &obj) const
		{
			return detail::tuple_hash(obj, std::make_index_sequence<sizeof...(T)>());
		}
	};

	template <typename T, size_t N>
	struct hasher<std::array<T, N>>
	{
		size_t operator()(const std::array<T, N> &obj) const
		{
			return collection_hash(obj);
		}
	};

	template <typename T>
	struct hasher
	<
		T,
		std::enable_if_t
		<
			!is_std_hashable_v<T>,
			std::void_t
			<
				decltype(std::begin(std::declval<T>())),
				decltype(++std::begin(std::declval<T>())),
				decltype(std::end(std::declval<T>()))
			>
		>
	>
	{
		size_t operator()(const T &obj) const
		{
			return collection_hash(obj);
		}
	};
}

#include "hash.hpp"

#endif
