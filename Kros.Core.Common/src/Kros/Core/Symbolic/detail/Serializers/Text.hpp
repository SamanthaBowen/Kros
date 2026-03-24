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

#ifndef Kros_Core_Symbolic_detail_Serializers_Text_hpp
#define Kros_Core_Symbolic_detail_Serializers_Text_hpp

#include <string>
#include <vector>
#include <Kros/Utils/array_view.hpp>
#include <Kros/Utils/Text/utf.hpp>

#include "Base.hpp"
#include "Integers.hpp"
#include "Collections.hpp"

namespace Kros::Core::detail
{
	template <typename Char, typename Int>
	struct SerializerCharacter
	{
		inline static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
		{
			return Serializer<Int>::Skip(data, meta, outMeta);
		}

		inline static Char Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			return Char(Serializer<Int>::Read(data, meta));
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, Char obj)
		{
			Serializer<Int>::Write(data, meta, Int(obj));
		}
	};

	template <>
	struct Serializer<char> :
		SerializerCharacter<char, uint8_t>
	{
	};

	template <>
	struct Serializer<char8_t> :
		SerializerCharacter<char8_t, uint16_t>
	{
	};

	template <>
	struct Serializer<char16_t> :
		SerializerCharacter<char16_t, uint16_t>
	{
	};

	template <>
	struct Serializer<char32_t> :
		SerializerCharacter<char32_t, uint32_t>
	{
	};

	template <typename T>
	struct Serializer<std::basic_string<T>> : SerializerVariableSizedCollection<T>
	{
		inline static std::basic_string<T> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			std::basic_string<T> result;

			const auto count = Serializer<uint64_t>::Read(data, meta);

			result.reserve(count);

			for (size_t i = 0; i < count; ++i)
				result.push_back(Serializer<T>::Read(data, meta));

			return result;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, std::basic_string_view<T> obj)
		{
			Serializer<uint64_t>::Write(data, meta, obj.size());

			for (const auto item : obj)
				Serializer<T>::Write(data, meta, item);
		}
	};

	template <>
	struct Serializer<Utils::Text::utf8>
	{
		inline static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
		{
			return Serializer<std::string>::Skip(data, meta, outMeta);
		}

		inline static Utils::Text::utf8 Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			return Serializer<std::string>::Read(data, meta);
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, Utils::Text::utf8_view obj)
		{
			Serializer<std::string>::Write(data, meta, obj);
		}
	};
}

#endif
