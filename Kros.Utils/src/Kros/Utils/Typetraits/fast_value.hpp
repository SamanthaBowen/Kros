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

#ifndef Kros_Utils_Typetraits_fast_value_hpp
#define Kros_Utils_Typetraits_fast_value_hpp

#include <type_traits>

namespace Kros::Utils
{
	namespace detail
	{
		template <typename T>
		using fast_var_return =
			std::conditional_t
			<
				sizeof(T) <= sizeof(T*),
				T,
				const T &
			>;

		template <typename T, typename Enabled = void>
		struct fast_const_arg
		{
			using type = T;
		};

		template <typename T>
		struct fast_const_arg<T, std::enable_if_t<sizeof(T) >= sizeof(T*)>>
		{
			using type = const T &;
		};

		template <typename Char, typename Traits>
		struct fast_const_arg<std::basic_string<Char, Traits>, void>
		{
			using type = std::basic_string_view<Char, Traits>;
		};

		template <typename Char, typename Traits>
		struct fast_const_arg<std::basic_string_view<Char, Traits>, void>
		{
			using type = std::basic_string_view<Char, Traits>;
		};
	}

	/*!
		\brief A type modifier for function results that are either returned by-reference or by-value depending on what's optimal.
	*/
	template <typename T>
	using fast_var_return_t =
		typename detail::fast_var_return<T>::type;

	/*!
		\brief A type modifier for arguments that are either passed by-reference or by-value depending on what's optimal.
	*/
	template <typename T>
	using fast_const_arg_t =
		typename detail::fast_const_arg<T>::type;
}

#endif
