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

#ifndef Kros_Utils_Typetraits_is_complete_hpp
#define Kros_Utils_Typetraits_is_complete_hpp

#include <type_traits>

namespace Kros::Utils
{
	template <typename T, typename Enable = void>
	struct is_complete :
		public std::false_type
	{
	};

	template <typename T>
	struct is_complete<T, std::enable_if_t<sizeof(T) == sizeof(T)>> :
		public std::true_type
	{
	};

	template <typename T>
	inline static constexpr const bool is_complete_v = is_complete<T>::value;
}

#endif
