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
			std::is_convertible_v<Struct, T> and std::is_convertible_v<T, Struct>
		>
	>
	{
		inline static T FromData(ObjectDataView data)
		{
			if (data.Type == T::symbolic_type())
			{
				auto canonicalEncoded = data.CanonicalEncoded;
				return Serializer<T>::Read(canonicalEncoded, data.Extra);
			}
			else
				throw std::bad_cast();
		}

		inline static ObjectData ToData(const T& obj)
		{
			ObjectData data { T::symbolic_type() };

			Serializer<T>::Write(data.CanonicalEncoded, &data.Extra, obj);
			return data;
		}
	};
}

#endif
