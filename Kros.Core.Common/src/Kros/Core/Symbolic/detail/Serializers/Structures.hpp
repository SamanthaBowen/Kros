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

#ifndef Kros_Core_Symbolic_detail_Serializers_Structures_hpp
#define Kros_Core_Symbolic_detail_Serializers_Structures_hpp

#include <type_traits>
#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Base.hpp"

namespace Kros::Core
{
	class Struct;
}

namespace Kros::Core::detail
{
	template <>
	struct Serializer<Struct>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static Struct Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const Struct& obj);
	};

	template <typename T>
	struct Serializer
	<
		T,
		std::enable_if_t
		<
			std::is_constructible_v<T, Struct> and std::is_constructible_v<Struct, T>
		>
	>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static T Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const T &obj);
	};
}

#include "Kros/Core/Symbolic/Struct.hpp"

namespace Kros::Core::detail
{
	template <typename T>
	inline T Serializer<T, std::enable_if_t<std::is_constructible_v<T, Struct> and std::is_constructible_v<Struct, T>>>::Read
	(
		Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta
	)
	{
		return static_cast<T>(Serializer<Struct>::Read(data, meta));
	}

	template <typename T>
	inline void Serializer<T, std::enable_if_t<std::is_constructible_v<T, Struct> and std::is_constructible_v<Struct, T>>>::Write
	(
		std::vector<uint8_t>& data, ObjectDataMeta* meta, const T &obj
	)
	{
		Serializer<Struct>::Write(data, meta, static_cast<Struct>(obj));
	}
}

#endif
