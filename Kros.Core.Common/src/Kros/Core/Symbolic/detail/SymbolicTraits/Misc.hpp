#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Misc_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Misc_hpp

#include <Kros/Core/Symbolic/Nullable.hpp>

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct SymbolicTraits<RootObject> :
	SymbolicTraitsPrimitiveImpl<RootObject, ObjectPrimitiveType::RootObject>
	{
	};

	template <>
	struct SymbolicTraits<std::nullptr_t> :
	SymbolicTraitsPrimitiveImpl<std::nullptr_t, ObjectPrimitiveType::Null>
	{
	};

	template <typename T>
	struct SymbolicTraits<Nullable<T>>
	{
		inline static bool Is(ObjectDataView data)
		{
			return SymbolicTraits<T>::Is(data) or SymbolicTraits<std::nullptr_t>::Is(data);
		}

		inline static Nullable<T> FromData(ObjectDataView data)
		{
			if (SymbolicTraits<std::nullptr_t>::Is(data))
				return SymbolicTraits<std::nullptr_t>::FromData(data);
			else
				return SymbolicTraits<T>::FromData(data);
		}

		inline static ObjectData ToData(const Nullable<T>& obj)
		{
			if (auto value = get_if(&obj))
				return SymbolicTraits<T>::ToData(*value);
			else
				return SymbolicTraits<std::nullptr_t>::ToData(nullptr);
		}
	};
}

#endif
