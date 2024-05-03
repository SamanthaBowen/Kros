#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Reflection_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Reflection_hpp

#include "../Serializers/Reflection.hpp"
#include "Base.hpp"

namespace Kros::Core
{
	class Symbol;
	class Interface;
	class Subsymbol;
	class InterfaceDefinition;
	class SymbolDefinition;
	class Expression;

	namespace Expressions
	{
		struct Access;
		struct Apply;
		struct Invoke;
		struct Literal;
		struct Placeholder;
		struct ComposeLambda;
		struct ComposeList;
		struct ComposeStruct;
	}
}

namespace Kros::Core::detail
{
	template <>
	struct SymbolicTraits<Symbol>
	{
		static Symbol FromData(ObjectDataView data);
		static ObjectData ToData(const Symbol& obj);
	};

	template <> struct SymbolicTraits<Interface> : SymbolicTraitsPrimitiveImpl<Interface, ObjectPrimitiveType::Interface> { };
	template <> struct SymbolicTraits<Subsymbol> : SymbolicTraitsPrimitiveImpl<Subsymbol, ObjectPrimitiveType::Subsymbol> { };

	template <> struct SymbolicTraits<InterfaceDefinition> : SymbolicTraitsPrimitiveImpl<InterfaceDefinition, ObjectPrimitiveType::InterfaceDefinition> { };
	template <> struct SymbolicTraits<SymbolDefinition> : SymbolicTraitsPrimitiveImpl<SymbolDefinition, ObjectPrimitiveType::SymbolDefinition> { };

	template <>
	struct SymbolicTraits<Expression>
	{
		static Expression FromData(ObjectDataView data);
		static ObjectData ToData(const Expression& obj);
	};

	template <> struct SymbolicTraits<Expressions::Access> : SymbolicTraitsPrimitiveImpl<Expressions::Access, ObjectPrimitiveType::Access> { };
	template <> struct SymbolicTraits<Expressions::Apply> : SymbolicTraitsPrimitiveImpl<Expressions::Apply, ObjectPrimitiveType::Apply> { };
	template <> struct SymbolicTraits<Expressions::Invoke> : SymbolicTraitsPrimitiveImpl<Expressions::Invoke, ObjectPrimitiveType::Invoke> { };
	template <> struct SymbolicTraits<Expressions::Literal> : SymbolicTraitsPrimitiveImpl<Expressions::Literal, ObjectPrimitiveType::Literal> { };
	template <> struct SymbolicTraits<Expressions::Placeholder> : SymbolicTraitsPrimitiveImpl<Expressions::Placeholder, ObjectPrimitiveType::Placeholder> { };
	template <> struct SymbolicTraits<Expressions::ComposeLambda> : SymbolicTraitsPrimitiveImpl<Expressions::ComposeLambda, ObjectPrimitiveType::ComposeLambda> { };
	template <> struct SymbolicTraits<Expressions::ComposeList> : SymbolicTraitsPrimitiveImpl<Expressions::ComposeList, ObjectPrimitiveType::ComposeList> { };
	template <> struct SymbolicTraits<Expressions::ComposeStruct> : SymbolicTraitsPrimitiveImpl<Expressions::ComposeStruct, ObjectPrimitiveType::ComposeStruct> { };
}

#endif
