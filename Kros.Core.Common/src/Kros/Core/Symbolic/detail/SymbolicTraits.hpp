#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_hpp

#include "ObjectDataView.hpp"
#include "ObjectData.hpp"

#include "Serializer.hpp"
#include "SymbolicTraits/Base.hpp"
#include "SymbolicTraits/Integers.hpp"
#include "SymbolicTraits/Functions.hpp"
#include "SymbolicTraits/Reflection.hpp"
#include "Kros/Core/Symbolic/detail/SymbolicTraits/Opaques.hpp"

namespace Kros::Core::detail
{
	template <>
	struct SymbolicTraits<Void> :
		SymbolicTraitsPrimitiveImpl<Void, ObjectPrimitiveType::Void>
	{
	};

	template <>
	struct SymbolicTraits<bool> :
		SymbolicTraitsPrimitiveImpl<bool, ObjectPrimitiveType::Bool>
	{
	};

	template <>
	struct SymbolicTraits<FiatDataClass> :
		SymbolicTraitsPrimitiveImpl<FiatDataClass, ObjectPrimitiveType::FiatDataClass>
	{
	};

	template <>
	struct SymbolicTraits<Struct> :
		SymbolicTraitsPrimitiveImpl<Struct, ObjectPrimitiveType::Struct>
	{
	};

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
}

#endif
