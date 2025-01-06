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
}

#endif
