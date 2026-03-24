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

#ifndef Kros_Utils_offset_of_hpp
#define Kros_Utils_offset_of_hpp

#include <cstdint>
#include <type_traits>

namespace Kros::Utils
{
	namespace detail
	{
		template <typename T, typename Enabled = void>
		struct offset_of_impl;

		// TODO: If the C++ standard allows for taking the address of a member of a dereference null, we do not need is_trivial.
		template <typename T>
		struct offset_of_impl<T, std::enable_if_t<std::is_standard_layout_v<T> and std::is_trivially_destructible_v<T>>>
		{
			template <typename U>
			inline static constexpr uintptr_t offset_of(U (T::*member_ptr))
			{
				T obj;

				return (const char *)(&(obj.*member_ptr)) - (const char *)(&obj);
			}
		};
	}

	template <typename T, typename U>
	inline constexpr uintptr_t offset_of(U (T::*member_ptr))
	{
		return detail::offset_of_impl<T>::offset_of(member_ptr);
	}

	template <typename T, typename U, std::size_t L>
	inline constexpr uintptr_t offset_of(U (T::*member_ptr)[L], std::size_t index)
	{
		return detail::offset_of_impl<T>::offset_of(member_ptr) + sizeof(U) * index;
	}
}

#endif
