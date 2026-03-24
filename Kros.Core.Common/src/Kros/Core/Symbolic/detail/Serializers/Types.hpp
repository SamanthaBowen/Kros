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

#ifndef Kros_Core_Symbolic_detail_Serializers_Types_hpp
#define Kros_Core_Symbolic_detail_Serializers_Types_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Base.hpp"
#include "Object.hpp"

namespace Kros::Core
{
	struct ConceptClassInfo;
	struct DataClassInfo;
	class ConceptClass;
	class DataClass;
	class FiatDataClass;
	class OpaqueClass;
}

namespace Kros::Core::detail
{
	template <>
	struct Serializer<ConceptClassInfo>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static ConceptClassInfo Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const ConceptClassInfo& obj);
	};

	template <>
	struct Serializer<DataClassInfo>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static DataClassInfo Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const DataClassInfo& obj);
	};

	template <>
	struct Serializer<FiatConceptClass>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static FiatConceptClass Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const FiatConceptClass& obj);
	};

	template <>
	struct Serializer<FiatDataClass>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static FiatDataClass Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const FiatDataClass& obj);
	};

	template <>
	struct Serializer<ConceptClass> :
		SerializerObject<ConceptClass>
	{
	};

	template <>
	struct Serializer<DataClass> :
		SerializerObject<DataClass>
	{
	};

	template <>
	struct Serializer<OpaqueClass>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static OpaqueClass Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, OpaqueClass obj);
	};
}

#endif
