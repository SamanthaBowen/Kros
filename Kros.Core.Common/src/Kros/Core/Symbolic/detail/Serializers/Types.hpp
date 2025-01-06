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
		static ConceptClassInfo Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const ConceptClassInfo& obj);
	};

	template <>
	struct Serializer<DataClassInfo>
	{
		static DataClassInfo Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const DataClassInfo& obj);
	};

	template <>
	struct Serializer<FiatConceptClass>
	{
		static FiatConceptClass Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const FiatConceptClass& obj);
	};

	template <>
	struct Serializer<FiatDataClass>
	{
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
		static OpaqueClass Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, OpaqueClass obj);
	};
}

#endif
