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

#ifndef Kros_Utils_Plusplus_hpp
#define Kros_Utils_Plusplus_hpp

#include <cstddef>
#include <cstring>
#include <string>

namespace Kros::Utils
{
	namespace detail
	{
		template <typename T>
		using type = T;
	}

	/*!
		\brief Reinterpret a pointer as a reference to an array of unknown size.

		\returns A reference to an array with the same address as the value of the items pointer.
	*/
	template <typename T>
	inline detail::type<T(&)[]> as_array(T *items)
	{
		return *reinterpret_cast<T(*)[]>(items);
	}

	/*!
		\brief Reinterpret a pointer as a reference to an array of unknown size.

		\returns A reference to an array with the same address as the value of the items pointer.
	*/
	template <typename T>
	inline detail::type<const T (&)[]> as_array(const T *items)
	{
		return *reinterpret_cast<const T (*)[]>(items);
	}

	/*!
		\brief Reinterpret a pointer as a reference to an array of size L.

		\tparam L The length of the interpreted array.
		\returns A reference to an array with the same address as the value of the items pointer.
	*/
	template <size_t L, typename T>
	inline detail::type<T(&)[L]> as_array(T *items)
	{
		return *reinterpret_cast<T(*)[L]>(items);
	}

	/*!
		\brief Reinterpret a pointer as a reference to an array of size L.

		\tparam L The length of the interpreted array.
		\returns A reference to an array with the same address as the value of the items pointer.
	*/
	template <size_t L, typename T>
	inline detail::type<const T (&)[L]> as_array(const T *items)
	{
		return *reinterpret_cast<const T (*)[L]>(items);
	}

	/*!
		\brief Reinterpret a null-terminated C-style string of known size as a string_view.
	*/
	template <size_t L>
	inline std::string_view as_nt_string_view(const char (&str)[L])
	{
		const char *begin = (const char *)(str);
		const char *end = (const char *)(std::memchr(begin, '\0', L));
		return std::string_view(begin, end ? (end - begin) : L);
	}

	/*!
		\brief Reinterpret a null-terminated C-style string of known size as a string_view.
	*/
	template <size_t L>
	inline std::string_view as_nt_string_view(const unsigned char (&str)[L])
	{
		const char *begin = (const char *)(str);
		const char *end = (const char *)(std::memchr(begin, '\0', L));
		return std::string_view(begin, end ? (end - begin) : L);
	}
}

#endif
