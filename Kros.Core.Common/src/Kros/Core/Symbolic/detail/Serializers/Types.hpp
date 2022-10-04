#ifndef Kros_Core_Symbolic_detail_Serializers_Types_hpp
#define Kros_Core_Symbolic_detail_Serializers_Types_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Base.hpp"
#include "Object.hpp"

namespace Kros::Core
{
	class DataClass;
	class FiatDataClass;
	class OpaqueClass;
}

namespace Kros::Core::detail
{
	template <>
	struct Serializer<FiatDataClass>
	{
		static FiatDataClass Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const FiatDataClass& obj);
	};

	template <>
	struct Serializer<DataClass> :
		SerializerObject<DataClass>
	{
	};

	template <>
	struct Serializer<OpaqueClass>
	{
		static OpaqueClass Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, OpaqueClass obj);
	};
}

#endif
