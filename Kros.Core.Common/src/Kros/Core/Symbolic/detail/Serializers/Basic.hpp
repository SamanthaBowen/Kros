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

#ifndef Kros_Core_Symbolic_detail_Serializers_Basic_hpp
#define Kros_Core_Symbolic_detail_Serializers_Basic_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>
#include <Kros/Utils/Pointers/value_ptr.hpp>

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct Serializer<bool>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static void WriteBuffer(std::vector<uint8_t>& data, ObjectDataMeta* meta, Utils::array_view<uint8_t>& buffer);
		static bool Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, bool obj);
	};

	template <typename T>
	struct Serializer<T, std::enable_if_t<std::is_enum_v<T>>>
	{
		inline static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
		{
			return Serializer<std::underlying_type_t<T>>::Skip(data, meta, outMeta);
		}

		inline static T Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			return T(Serializer<std::underlying_type_t<T>>::Read(data, meta));
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const T& obj)
		{
			Serializer<std::underlying_type_t<T>>::Write(data, meta, std::underlying_type_t<T>(obj));
		}
	};

	template <typename T>
	struct Serializer<Kros::Utils::value_ptr<T>>
	{
		inline static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
		{
			return Serializer<T>::Skip(data, meta, outMeta);
		}

		static Kros::Utils::value_ptr<T> Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta)
		{
			return Serializer<T>::Read(data, meta);
		}

		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const Kros::Utils::value_ptr<T>& obj)
		{
			Serializer<T>::Write(data, meta, *obj);
		}
	};
}

#endif
