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

#ifndef Kros_Utils_Typetraits_underlying_type_hpp
#define Kros_Utils_Typetraits_underlying_type_hpp

#include <type_traits>

namespace Kros::Utils
{
	/*!
		\brief Similar to std::underlying_type, but gives back T if T is not an enum.
	*/
	template <typename T, typename Enable = void>
	struct underlying_type
	{
		using type = T;
	};

	template <typename T>
	struct underlying_type<T, std::enable_if_t<std::is_enum_v<T>>> :
		std::underlying_type<T>
	{
	};

	template <typename T>
	using underlying_type_t = typename underlying_type<T>::type;
}

#endif
