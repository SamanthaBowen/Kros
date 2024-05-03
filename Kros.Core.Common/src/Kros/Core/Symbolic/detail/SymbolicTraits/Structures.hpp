#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Structures_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Structures_hpp

#include "../Serializers/Structures.hpp"
#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct SymbolicTraits<Struct> :
		SymbolicTraitsPrimitiveImpl<Struct, ObjectPrimitiveType::Struct>
	{
	};

	template <typename T>
	struct SymbolicTraits
	<
		T,
		std::enable_if_t
		<
			std::is_constructible_v<T, Struct> and std::is_constructible_v<Struct, T>
		>
	>
	{
		inline static T FromData(ObjectDataView data)
		{
			if (data.Type == T::symbolic_type())
			{
				auto canonicalEncoded = data.CanonicalEncoded;
				return Serializer<T>::Read(canonicalEncoded, data.Meta);
			}
			else
				throw std::bad_cast();
		}

		inline static ObjectData ToData(const T& obj)
		{
			ObjectData data { T::symbolic_type() };

			Serializer<T>::Write(data.CanonicalEncoded, &data.Meta, obj);
			return data;
		}
	};
}

#endif
