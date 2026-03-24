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

#ifndef Kros_Core_Symbolic_detail_Serializers_Integers_hpp
#define Kros_Core_Symbolic_detail_Serializers_Integers_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct Serializer<uint8_t>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static uint8_t Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, uint8_t obj);
	};

	template <>
	struct Serializer<uint16_t>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static uint16_t Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, uint16_t obj);
	};

	template <>
	struct Serializer<uint32_t>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static uint32_t Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, uint32_t obj);
	};

	template <>
	struct Serializer<uint64_t>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static uint64_t Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, uint64_t obj);
	};

	template <typename T, typename Unsigned>
	struct SerializerSigned
	{
		inline static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
		{
			return Serializer<Unsigned>::Skip(data, meta, outMeta);
		}

		inline static T Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			// C++20 seems to require that casting be implemented using two's complement.
			return T(Serializer<Unsigned>::Read(data, meta));
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, T obj)
		{
			// C++20 seems to require that casting be implemented using two's complement.
			Serializer<Unsigned>::Write(data, meta, Unsigned(obj));
		}
	};

	template <> struct Serializer<int8_t> : SerializerSigned<int8_t, uint8_t> {};
	template <> struct Serializer<int16_t> : SerializerSigned<int16_t, uint16_t> {};
	template <> struct Serializer<int32_t> : SerializerSigned<int32_t, uint32_t> {};
	template <> struct Serializer<int64_t> : SerializerSigned<int64_t, uint64_t> {};
}

#endif
