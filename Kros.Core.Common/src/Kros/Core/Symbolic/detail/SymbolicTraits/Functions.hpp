#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Functions_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Functions_hpp

#include "../Serializers/Functions.hpp"
#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct SymbolicTraits<Lambda> :
		SymbolicTraitsPrimitiveImpl<Lambda, ObjectPrimitiveType::Lambda>
	{
	};

	template <>
	struct SymbolicTraits<OpaqueProc> :
		SymbolicTraitsPrimitiveImpl<OpaqueProc, ObjectPrimitiveType::OpaqueProc>
	{
	};
}

#endif
