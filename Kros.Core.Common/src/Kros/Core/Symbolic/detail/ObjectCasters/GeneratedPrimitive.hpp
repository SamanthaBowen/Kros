#ifndef Kros_Core_Symbolic_detail_ObjectCasters_GeneratedPrimitive_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_GeneratedPrimitive_hpp

#include "Kros/Core/Symbolic/Object.hpp"
#include "Kros/Core/Symbolic/detail/ObjectEncodingType.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Base.hpp"

namespace Kros::Core::detail
{
	template <typename T, ObjectPrimitiveType PrimitiveType>
	struct GeneratedPrimitiveObjectCaster
	{
		inline static bool Is(const Object& obj)
		{
			return obj.mData.Type == PrimitiveType;
		}

		inline static Object ToObject(const T& val)
		{
			std::vector<uint8_t> data;
			ObjectDataMeta meta;
			Serializer<T>::Write(data, &meta, val);
			return ObjectData(PrimitiveType, std::move(data), std::move(meta));
		}

		inline static T FromObject(const Object& obj)
		{
			if (obj.mData.Type == PrimitiveType)
			{
				Utils::array_view<uint8_t> data = obj.mData.CanonicalEncoded;
				return Serializer<T>::Read(data, &obj.mData.Meta);
			}
			else
				throw std::bad_cast();
		}
	};
}

#endif
