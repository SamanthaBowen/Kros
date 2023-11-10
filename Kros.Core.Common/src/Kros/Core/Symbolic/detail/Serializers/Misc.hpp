#ifndef Kros_Core_Symbolic_detail_Serializers_Misc_hpp
#define Kros_Core_Symbolic_detail_Serializers_Misc_hpp

#include <cstddef>
#include <optional>
#include <vector>
#include <Kros/Utils/array_view.hpp>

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
		SerializerVoid<Void>
	{
	};

	template <>
	struct Serializer<RootObject> :
		SerializerVoid<RootObject>
	{
	};

	template <>
	struct Serializer<std::nullptr_t>
	{
		static void Skip(Utils::array_view<uint8_t>& data);
		static std::nullptr_t Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, std::nullptr_t obj);
	};

	template <typename T>
	struct Serializer<std::optional<T>>
	{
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
}

#endif
