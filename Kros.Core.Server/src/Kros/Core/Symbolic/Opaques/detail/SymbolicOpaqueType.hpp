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

#ifndef Kros_Core_Symbolic_Opaques_detail_SymbolicOpaqueType_hpp
#define Kros_Core_Symbolic_Opaques_detail_SymbolicOpaqueType_hpp

#include <type_traits>

namespace Kros::Core::detail
{
	template <typename T, typename Enabled = void>
	struct has_symbolic_type :
	public std::bool_constant<false>
	{
	};

	template <typename T>
	struct has_symbolic_type<T, std::void_t<decltype(T::symbolic_type())>> :
	public std::bool_constant<true>
	{
	};

	template <typename T>
	class is_symbolic_standard_constructible :
	public std::bool_constant<is_symbolic_constructible_v<T> and std::is_constructible_v<T, Object>>
	{
	};

	template <typename T>
	inline static const bool has_symbolic_type_v = has_symbolic_type<T>::value;

	template <typename T>
	inline static const bool is_symbolic_standard_constructible_v = is_symbolic_standard_constructible<T>::value;

	template <typename Tuple, typename Enabled = void>
	struct filter_symbolic;

	template <typename T0, typename... TRest>
	struct filter_symbolic<std::tuple<T0, TRest...>, std::enable_if_t<has_symbolic_type_v<T0>>>
	{
		using type = decltype(std::tuple_cat(std::declval<std::tuple<T0>>(), std::declval<typename filter_symbolic<std::tuple<TRest...>>::type>()));
	};

	template <typename T0, typename... TRest>
	struct filter_symbolic<std::tuple<T0, TRest...>, std::enable_if_t<!has_symbolic_type_v<T0>>>
	{
		using type = typename filter_symbolic<std::tuple<TRest...>>::type;
	};

	template <>
	struct filter_symbolic<std::tuple<>, void>
	{
		using type = std::tuple<>;
	};

	template <typename Tuple>
	using filter_symbolic_t = typename filter_symbolic<Tuple>::type;

	template <typename T>
	struct symbolic_direct_bases
	{
		using value = filter_symbolic_t<typename T::direct_bases>;
	};

	template <typename T>
	using symbolic_direct_bases_v = symbolic_direct_bases<T>::value;
}

#endif
