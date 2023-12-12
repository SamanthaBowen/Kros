#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Opaque_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Opaque_hpp

#include "../Serializers/Opaques.hpp"
#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct SymbolicTraits<std::shared_ptr<Opaque>> :
		SymbolicTraitsPrimitiveImpl<std::shared_ptr<Opaque>, ObjectPrimitiveType::Opaque>
	{
	};

	template <>
	struct SymbolicTraits<Opaque*> :
		SymbolicTraitsPrimitiveImpl<Opaque*, ObjectPrimitiveType::Opaque>
	{
	};

	template <>
	struct SymbolicTraits<OpaqueAccess> :
		SymbolicTraitsPrimitiveImpl<OpaqueAccess, ObjectPrimitiveType::Opaque>
	{
	};

	template <>
	struct SymbolicTraits<OpaqueStub> :
		SymbolicTraitsPrimitiveImpl<OpaqueStub, ObjectPrimitiveType::OpaqueStub>
	{
	};

	template <>
	struct SymbolicTraits<OpaqueClassInfo> :
		SymbolicTraitsPrimitiveImpl<OpaqueClassInfo, ObjectPrimitiveType::OpaqueClassInfo>
	{
	};
}

#endif
