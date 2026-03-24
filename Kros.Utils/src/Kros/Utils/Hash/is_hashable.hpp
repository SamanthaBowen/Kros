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

#ifndef Kros_Utils_Hash_is_hashable_hpp
#define Kros_Utils_Hash_is_hashable_hpp

#include <functional>
#include <boost/functional/hash.hpp>

namespace Kros::Utils
{
	/*!
		\brief A type trait to determine if objects of type T can be hashed by std::hash.

		\tparam T The type of the hashed object.
	*/
	template <typename T, typename Enable = void>
	struct is_std_hashable :
		public std::false_type
	{
	};

	template <typename T>
	struct is_std_hashable<T, std::void_t<decltype(std::hash<T>())>> :
		public std::true_type
	{
	};

	/*!
		\brief A type trait to determine if objects of type T can be hashed by a Boost-style argument-dependent lookup hash_value function.

		\tparam T The type of the hashed object.
	*/
	template <typename T, typename Enable = void>
	struct is_boost_hashable :
		public std::false_type
	{
	};

	template <typename T>
	struct is_boost_hashable<T, std::void_t<decltype(hash_value(std::declval<T>()))>> :
		public std::true_type
	{
	};

	template <typename T, typename Enable = void>
	struct has_hash_code_member_func :
		public std::false_type
	{
	};

	template <typename T>
	struct has_hash_code_member_func<T, std::void_t<decltype(std::declval<T>().hash_code())>> :
		public std::true_type
	{
	};

	template <typename T>
	constexpr bool is_std_hashable_v = is_std_hashable<T>::value;

	template <typename T>
	constexpr bool is_boost_hashable_v = is_boost_hashable<T>::value;

	template <typename T>
	constexpr bool has_hash_code_member_func_v = has_hash_code_member_func<T>::value;
}

#endif
