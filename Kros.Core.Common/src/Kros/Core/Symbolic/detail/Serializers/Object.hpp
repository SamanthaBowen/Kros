#ifndef Kros_Core_Symbolic_detail_Serializers_Object_hpp
#define Kros_Core_Symbolic_detail_Serializers_Object_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Base.hpp"

#include "Kros/Core/Symbolic/Object.hpp"

namespace Kros::Core::detail
{
	template <>
	struct Serializer<Object>
	{
		static Object Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra);
		static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const Object& obj);
	};

	template <typename T>
	struct SerializerObject
	{
		inline static T Read(Utils::array_view<uint8_t>& data, const ObjectDataExtra* extra)
		{
			return T(Serializer<Object>::Read(data, extra));
		}

		inline static void Write(std::vector<uint8_t>& data, ObjectDataExtra* extra, const T& obj)
		{
			Serializer<Object>::Write(data, extra, Object(obj));
		}
	};
}

#endif
