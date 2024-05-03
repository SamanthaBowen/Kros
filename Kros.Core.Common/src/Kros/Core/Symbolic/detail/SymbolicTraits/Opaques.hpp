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

	template <typename T>
	struct SymbolicTraits<std::shared_ptr<T>, std::enable_if_t<std::is_base_of_v<Opaque, T>>> :
		SymbolicTraitsPrimitiveImpl<std::shared_ptr<T>, ObjectPrimitiveType::Opaque>
	{
	};

	template <typename T>
	struct SymbolicTraits<T*, std::enable_if_t<std::is_base_of_v<Opaque, T>>> :
		SymbolicTraitsPrimitiveImpl<T*, ObjectPrimitiveType::Opaque>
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

	template <>
	struct SymbolicTraits<OpaqueProc> :
		SymbolicTraitsPrimitiveImpl<OpaqueProc, ObjectPrimitiveType::OpaqueProc>
	{
	};

	template <>
	struct SymbolicTraits<OpaqueConstructor> :
		SymbolicTraitsPrimitiveImpl<OpaqueConstructor, ObjectPrimitiveType::OpaqueConstructor>
	{
	};
}

#endif
