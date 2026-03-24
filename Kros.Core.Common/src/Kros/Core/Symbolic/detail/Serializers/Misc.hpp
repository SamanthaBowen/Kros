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

#ifndef Kros_Core_Symbolic_detail_Serializers_Misc_hpp
#define Kros_Core_Symbolic_detail_Serializers_Misc_hpp

#include <cstddef>
#include <optional>
#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Kros/Core/Symbolic/MapEntry.hpp"

#include "Base.hpp"
#include "Basic.hpp"

namespace Kros::Core
{
	class RootObject;
	struct Void;
}

namespace Kros::Core::detail
{
	template <>
	struct Serializer<Void> :
		SerializerEmpty<Void>
	{
	};

	template <>
	struct Serializer<RootObject> :
		SerializerEmpty<RootObject>
	{
	};

	template <>
	struct Serializer<std::nullptr_t>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static std::nullptr_t Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, std::nullptr_t obj);
	};

	template <typename T>
	struct Serializer<std::optional<T>>
	{
		inline static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
		{
			if (Serializer<bool>::Read(data, meta))
				Serializer<T>::Skip(data, meta, outMeta);
		}

		inline static std::optional<T> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			if (Serializer<bool>::Read(data, meta))
				return Serializer<T>::Read(data, meta);
			else
				return std::nullopt;
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const std::optional<T>& obj)
		{
			Serializer<bool>::Write(data, meta, obj.has_value());

			if (obj)
				Serializer<T>::Write(data, meta, *obj);
		}
	};

	template <typename K, typename V>
	struct Serializer<MapEntry<K, V>>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
		{
			Serializer<K>::Skip(data, meta, outMeta);
			Serializer<V>::Skip(data, meta, outMeta);
		}

		static MapEntry<K, V> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			return MapEntry<K, V> { Serializer<K>::Read(data, meta), Serializer<V>::Read(data, meta) };
		}

		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const MapEntry<K, V>& obj)
		{
			Serializer<K>::Write(data, meta, obj.Key);
			Serializer<V>::Write(data, meta, obj.Value);
		}
	};
}

#endif
