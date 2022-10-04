#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Opaques_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Opaques_hpp

#include "Kros/Core/Symbolic/detail/SymbolicTraits/Opaque.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Opaques.hpp"
#include "Kros/Core/Symbolic/detail/SymbolicTraits/Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct SymbolicTraits<std::shared_ptr<OpaqueStub>> :
		SymbolicTraitsPrimitiveImpl<std::shared_ptr<OpaqueStub>, ObjectPrimitiveType::Opaque>
	{
	};
}

#endif
