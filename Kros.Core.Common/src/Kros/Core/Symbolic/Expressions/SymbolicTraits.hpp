#ifndef Kros_Core_Symbolic_Expressions_SymbolicTraits_hpp
#define Kros_Core_Symbolic_Expressions_SymbolicTraits_hpp

#include "Access.hpp"
#include "Apply.hpp"
#include "Invoke.hpp"
#include "Literal.hpp"
#include "Placeholder.hpp"
#include "ComposeLambda.hpp"
#include "ComposeList.hpp"
#include "ComposeStruct.hpp"

#include "Kros/Core/Symbolic/detail/SymbolicTraits/GeneratedDataClass.hpp"
#include "Kros/Core/Symbolic/Standard/Reflection.hpp"

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<Expressions::Access> :
		GeneratedDataClassSymbolicTraits
		<
			Expressions::Access,
			SymbolicTypeExportTraits<&Standard::Access::symbol>,
			SymbolicCanonicalStructFieldTraits<Standard::Access::Container::symbol, &Expressions::Access::Container>,
			SymbolicCanonicalStructFieldTraits<Standard::Access::Field::symbol, &Expressions::Access::Field>
		>
	{
	};

	template <>
	struct SymbolicTraits<Expressions::Apply> :
		GeneratedDataClassSymbolicTraits
		<
			Expressions::Apply,
			SymbolicTypeExportTraits<&Standard::Apply::symbol>,
			SymbolicCanonicalStructFieldTraits<Standard::Apply::Function::symbol, &Expressions::Apply::Function>,
			SymbolicCanonicalStructFieldTraits<Standard::Apply::Argument::symbol, &Expressions::Apply::Argument>
		>
	{
	};

	template <>
	struct SymbolicTraits<Expressions::ComposeLambda> :
		GeneratedDataClassSymbolicTraits
		<
			Expressions::ComposeLambda,
			SymbolicTypeExportTraits<&Standard::ComposeLambda::symbol>,
			SymbolicCanonicalStructFieldTraits<Standard::ComposeLambda::Parameter::symbol, &Expressions::ComposeLambda::Parameter>,
			SymbolicCanonicalStructFieldTraits<Standard::ComposeLambda::Body::symbol, &Expressions::ComposeLambda::Body>
		>
	{
	};

	template <>
	struct SymbolicTraits<Expressions::ComposeList> :
		GeneratedDataClassSymbolicTraits
		<
			Expressions::ComposeList,
			SymbolicTypeExportTraits<&Standard::ComposeList::symbol>,
			SymbolicCanonicalFieldTraits<Standard::ComposeList::Items::symbol, &Expressions::ComposeList::Items>
		>
	{
	};

	template <>
	struct SymbolicTraits<Expressions::ComposeStruct> :
		GeneratedDataClassSymbolicTraits
		<
			Expressions::ComposeStruct,
			SymbolicTypeExportTraits<&Standard::ComposeStruct::symbol>,
			SymbolicCanonicalFieldTraits<Standard::ComposeStruct::MemberOverrides::symbol, &Expressions::ComposeStruct::MemberOverrides>
		>
	{
	};

	template <>
	struct SymbolicTraits<Expressions::Invoke> :
		GeneratedDataClassSymbolicTraits
		<
			Expressions::Invoke,
			SymbolicTypeExportTraits<&Standard::Invoke::symbol>,
			SymbolicCanonicalFieldTraits<Standard::Invoke::Procedure::symbol, &Expressions::Invoke::Procedure>
		>
	{
	};

	template <>
	struct SymbolicTraits<Expressions::Literal> :
		GeneratedDataClassSymbolicTraits
		<
			Expressions::Literal,
			SymbolicTypeExportTraits<&Standard::Literal::symbol>,
			SymbolicCanonicalFieldTraits<Standard::Literal::Value::symbol, &Expressions::Literal::Value>
		>
	{
	};

	template <>
	struct SymbolicTraits<Expressions::Placeholder> :
		GeneratedDataClassSymbolicTraits
		<
			Expressions::Placeholder,
			SymbolicTypeExportTraits<&Standard::Placeholder::symbol>,
			SymbolicCanonicalFieldTraits<&Standard::Placeholder::Identifier::symbol, &Expressions::Placeholder::Identifier>
		>
	{
	};
}

#endif
