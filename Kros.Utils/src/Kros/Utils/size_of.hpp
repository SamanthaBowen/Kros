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

#ifndef Kros_Utils_size_of_hpp
#define Kros_Utils_size_of_hpp

#include <cstdint>
#include <type_traits>

#include "Math/Functions.hpp"

namespace Kros::Utils
{
	namespace detail
	{
		template <typename T>
		struct size_of_info
		{
			inline static constexpr size_t size				= sizeof(T);
			inline static constexpr size_t size_in_bytes	= size/sizeof(uint8_t);
			inline static constexpr size_t size_in_bits		= 8*size/sizeof(uint8_t);
		};
	}

	template <typename T>
	inline constexpr size_t size_of = detail::size_of_info<T>::size;

	template <typename T>
	inline constexpr size_t size_of_in_bytes = detail::size_of_info<T>::size_in_bytes;

	template <typename T>
	inline constexpr size_t size_of_in_bits = detail::size_of_info<T>::size_in_bits;
}

#endif
