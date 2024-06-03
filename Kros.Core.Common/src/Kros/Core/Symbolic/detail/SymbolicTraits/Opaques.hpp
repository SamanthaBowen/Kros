#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Opaque_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Opaque_hpp

#include "../Serializers/Opaques.hpp"
#include "Base.hpp"

namespace Kros::Core
{
	template <typename T>
	class OpaqueClassPrivate;

	class OpaqueProcFunc;
	class OpaqueConstructorFunc;
	class Constructor;
	class ConcreteConstructor;
}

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

	// TODO: This is incorrect since primitive Is only checks primitive and not the Opaque Class.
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

	template <>
	struct SymbolicTraits<OpaqueClass>
	{
		static bool Is(ObjectDataView data);
		static OpaqueClass FromData(ObjectDataView data);
		static ObjectData ToData(const OpaqueClass& obj);
	};

	template <>
	struct SymbolicTraits<OpaqueClassPrivate<void>>
	{
		static bool Is(ObjectDataView data);
		static OpaqueClassPrivate<void> FromData(ObjectDataView data);
		static ObjectData ToData(const OpaqueClassPrivate<void>& obj);
	};

	template <>
	struct SymbolicTraits<OpaqueProcFunc>
	{
		static bool Is(ObjectDataView data);
		static OpaqueProcFunc FromData(ObjectDataView data);
		static ObjectData ToData(const OpaqueProcFunc& obj);
	};

	template <>
	struct SymbolicTraits<OpaqueConstructorFunc>
	{
		static bool Is(ObjectDataView data);
		static OpaqueConstructorFunc FromData(ObjectDataView data);
		static ObjectData ToData(const OpaqueConstructorFunc& obj);
	};

	template <>
	struct SymbolicTraits<Constructor>
	{
		// TODO: static bool Is(ObjectDataView data);
		static Constructor FromData(ObjectDataView data);
		static ObjectData ToData(const Constructor& obj);
	};

	template <>
	struct SymbolicTraits<ConcreteConstructor>
	{
		// TODO: static bool Is(ObjectDataView data);
		static ConcreteConstructor FromData(ObjectDataView data);
		static ObjectData ToData(const ConcreteConstructor& obj);
	};
}

#endif
