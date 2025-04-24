#include <Kros/Core/Symbolic/Standard/Standard.hpp>

#include "Kros/Core/Symbolic/detail/SymbolicTraits/Kros.hpp"
#include "Kros/Core/Symbolic/IntrinsicFuncs.hpp"
#include "Kros/Core/Symbolic/RootObject.hpp"
#include "Kros/Core/Symbolic/Expressions/Literal.hpp"
#include "Kros/Core/Symbolic/Expressions/Placeholder.hpp"
#include <Kros/Core/Symbolic/Opaques/ConcreteConstructor.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFunc.hpp>
#include "Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp"

using namespace std;
using namespace Kros;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Core::Expressions;

namespace
{
	SymbolDefinition DefineGlobalMemberSymbol(Symbol symbol, Object value)
	{
		return
			SymbolDefinition
			{
				move(symbol),
				Lambda(Placeholder(0), Literal { move(value) })
			};
	}

	SymbolDefinition DefineFieldSymbol(Symbol symbol, Function function)
	{
		Expression procedureExpr = Apply { (Expression)Literal { (Object)move(function) }, (Expression)Placeholder(0) };

		return
			SymbolDefinition
			{
				move(symbol),
				Lambda(Placeholder(0), move(procedureExpr))
			};
	}

	SymbolDefinition DefineConstantFieldSymbol(Symbol symbol, OpaqueProcFunc function)
	{
		Expression procedureExpr = Apply { (Expression)Literal { (shared_ptr<Opaque>)move(function) }, (Expression)Placeholder(0) };

		return
			SymbolDefinition
			{
				move(symbol),
				Lambda(Placeholder(0), Invoke { move(procedureExpr) })
			};
	}

	// TODO: Rename to clarify that one can only override if function doesn't handle argument.'
	template <typename R, typename Arg>
	SymbolDefinition DefineOverridableConstantFieldSymbol(Symbol symbol, R (*function)(Arg))
	{
		return
			DefineConstantFieldSymbol
			(
				symbol,
				OpaqueProcFunc::ExportCurriedProcedure<Object (Object)>
				(
					[symbol, function {move(function)}] (Object&& a) -> Object
					{
						if (a.Is<Arg>())
							return function((Arg)move(a));
						else
							return a.GetOverride(symbol);
					}
				)
			);
	}

	template <typename R, typename Arg>
	SymbolDefinition DefineOverridableConstantFieldSymbol(Symbol symbol, R (Arg::*function)())
	{
		return
			DefineConstantFieldSymbol
			(
				symbol,
				OpaqueProcFunc::ExportCurriedProcedure<Object (Object)>
				(
					[symbol, function {move(function)}] (Object&& a) -> Object
					{
						if (a.Is<Arg>())
							return invoke(function, (Arg&)move(a));
						else
							return a.GetOverride(symbol);
					}
				)
			);
	}

	template <typename R, typename Arg>
	SymbolDefinition DefineOverridableConstantFieldSymbol(Symbol symbol, R (Arg::*function)() const)
	{
		return
			DefineConstantFieldSymbol
			(
				symbol,
				OpaqueProcFunc::ExportCurriedProcedure<Object (Object)>
				(
					[symbol, function {move(function)}] (Object&& a) -> Object
					{
						if (a.Is<Arg>())
							return invoke(function, (const Arg&)move(a));
						else
							return a.GetOverride(symbol);
					}
				)
			);
	}

	Object GetStandardGlobal(Core::Symbol symbol)
	{
		Core::Expression function = Core::Expressions::Literal { Standard::definition().GetSymbolDefinition(symbol).FieldDefinition.value() };
		Core::Expression argument = Core::Expressions::Literal { Core::RootObject {} };

		return
			ThisContext::Evaluate
			(
				Core::Expressions::Apply { move(function), move(argument) }
			);
	}
}

Core::InterfaceDefinition Standard::definition()
{
	Core::InterfaceDefinition def { Standard::interface() };

	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Void::symbol(), Standard::Void::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Bool::symbol(), Standard::Bool::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Integer::symbol(), Standard::Integer::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::DataClass::symbol(), Standard::DataClass::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::FiatConceptClass::symbol(), Standard::FiatConceptClass::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::FiatDataClass::symbol(), Standard::FiatDataClass::value()));

	// Functions and Procedures
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Lambda::symbol(), Standard::Lambda::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::IntrinsicFunc::symbol(), Standard::IntrinsicFunc::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::ReturnProc::symbol(), Standard::ReturnProc::value()));

	// Access Levels
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::PrivateAccess::symbol(), Standard::PrivateAccess::value()));

	// Structures
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Struct::symbol(), Standard::Struct::value()));

	// Opaques
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Opaque::symbol(), Standard::Opaque::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueStub::symbol(), Standard::OpaqueStub::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueClass::symbol(), Standard::OpaqueClass::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueClassCreation::symbol(), Standard::OpaqueClassCreation::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueClassInfo::symbol(), Standard::OpaqueClassInfo::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueClassInit::symbol(), Standard::OpaqueClassInit::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueClassInit::symbol(), Standard::OpaqueClassInit::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueProcFunc::symbol(), Standard::OpaqueProcFunc::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueProc::symbol(), Standard::OpaqueProc::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::ConstructorInfo::symbol(), Standard::ConstructorInfo::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueConstructorFunc::symbol(), Standard::OpaqueConstructorFunc::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueConstructor::symbol(), Standard::OpaqueConstructor::value()));

	// TODO: Allow directly accessing OpaqueClassInfo.DirectBases via a OpaqueClass and OpaqueClassInfo and not just _OpaqueClassInfo.struct.
	def.AddSymbolDefinition
		(
			DefineConstantFieldSymbol
			(
				Standard::OpaqueClass::Info::symbol(),
				Core::OpaqueProcFunc(&Core::OpaqueClass::GetInfo)
			)
		);

	def.AddSymbolDefinition
		(
			DefineOverridableConstantFieldSymbol
			(
				Standard::OpaqueClassInit::StandardConstructorFunction::symbol(),
				&Core::OpaqueClass::GetStandardConstructorFunction
			)
		);

	// TODO: Have this field work for all Constructors (including OpaqueConstructor).
	def.AddSymbolDefinition
		(
			DefineConstantFieldSymbol
			(
				Standard::Constructor::Info::symbol(),
				Core::OpaqueProcFunc(&Core::OpaqueConstructorFunc::GetInfo)
			)
		);

	// TODO: Define with lambda using Core::OpaqueClass::GetStandardConstructorFunction.
	def.AddSymbolDefinition
		(
			DefineFieldSymbol
			(
				Standard::OpaqueClass::CreateWith::symbol(),
				Core::OpaqueProcFunc::ExportCurriedProcedure(&Core::OpaqueClass::CreateInstance)
			)
		);

	def.AddSymbolDefinition
		(
			DefineFieldSymbol
			(
				Standard::ConcreteConstructor::Create::symbol(),
				Core::OpaqueProcFunc(&Core::ConcreteConstructor::CreateInstance)
			)
		);

	// Collections
	// TODO: List
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Multiset::symbol(), Standard::Multiset::value()));

	// Reflection
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Interface::symbol(), Standard::Interface::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Subsymbol::symbol(), Standard::Subsymbol::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::InterfaceDefinition::symbol(), Standard::InterfaceDefinition::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::SymbolDefinition::symbol(), Standard::SymbolDefinition::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Access::symbol(), Standard::Access::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Apply::symbol(), Standard::Apply::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Invoke::symbol(), Standard::Invoke::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Literal::symbol(), Standard::Literal::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Placeholder::symbol(), Standard::Placeholder::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::ComposeLambda::symbol(), Standard::ComposeLambda::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::ComposeList::symbol(), Standard::ComposeList::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::ComposeStruct::symbol(), Standard::ComposeStruct::value()));

	// Resources
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Uri::symbol(), Core::FiatDataClass::Export<uri>()));

	// Text
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::TextCodepoint::symbol(), Standard::TextCodepoint::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Text::symbol(), Standard::Text::value()));

	// Misc
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::RootObject::symbol(), Standard::RootObject::value()));
	// TODO: Nullable

	return def;
}

FiatDataClass Standard::Void::value()
{
	return Core::FiatDataClass { Standard::Void::symbol(), {} };
}

FiatDataClass Standard::Bool::value()
{
	return Core::FiatDataClass { Standard::Bool::symbol(), {} };
}

FiatDataClass Standard::Integer::value()
{
	return Core::FiatDataClass { Standard::Integer::symbol(), {} };
}

FiatConceptClass Standard::DataClass::value()
{
	return Core::FiatConceptClass { Standard::DataClass::symbol(), {} };
}

FiatDataClass Standard::FiatConceptClass::value()
{
	return Core::FiatDataClass { Standard::FiatConceptClass::symbol(), {} };
}

FiatDataClass Standard::FiatDataClass::value()
{
	return Core::FiatDataClass { Standard::FiatDataClass::symbol(), DataClassInfo { { DataClass::value() }, {} } };
}

FiatDataClass Standard::Lambda::value()
{
	return Core::FiatDataClass { Standard::Lambda::symbol(), {} };
}

FiatDataClass Standard::IntrinsicFunc::value()
{
	return Core::FiatDataClass { Standard::IntrinsicFunc::symbol(), {} };
}

FiatDataClass Standard::ReturnProc::value()
{
	return Core::FiatDataClass { Standard::ReturnProc::symbol(), {} };
}

Function Standard::PrivateAccess::value()
{
	return Core::IntrinsicFunc { Standard::PrivateAccess::symbol() };
}

FiatDataClass Standard::Struct::value()
{
	return Core::FiatDataClass { Standard::Struct::symbol(), {} };
}

FiatDataClass Standard::Opaque::value()
{
	return Core::FiatDataClass { Standard::Opaque::symbol(), {} };
}

FiatDataClass Standard::OpaqueStub::value()
{
	return Core::FiatDataClass { Standard::OpaqueStub::symbol(), {} };
}

OpaqueClass Standard::OpaqueClass::value()
{
	return Core::OpaqueClass::symbolic_type();
}

FiatDataClass Standard::OpaqueClassCreation::value()
{
	return Core::FiatDataClass { Standard::OpaqueClassCreation::symbol(), { {}, { Standard::Struct::symbol() } } };
}

FiatDataClass Standard::OpaqueClassInfo::value()
{
	return Core::FiatDataClass { Standard::OpaqueClassInfo::symbol(), { {}, { Standard::Struct::symbol() } } };
}

FiatDataClass Standard::OpaqueClassInit::value()
{
	return Core::FiatDataClass { Standard::OpaqueClassInit::symbol(), { {}, { Standard::Struct::symbol() } } };
}

OpaqueClass Standard::OpaqueProcFunc::value()
{
	return Core::OpaqueProcFunc::symbolic_type();
}

FiatDataClass Standard::OpaqueProc::value()
{
	return Core::FiatDataClass { Standard::OpaqueProc::symbol(), {} };
}

FiatDataClass Standard::ConstructorInfo::value()
{
	return Core::FiatDataClass { Standard::ConstructorInfo::symbol(), { {}, { Standard::Struct::symbol() } } };
}

OpaqueClass Standard::OpaqueConstructorFunc::value()
{
	return Core::OpaqueConstructorFunc::symbolic_type();
}

FiatDataClass Standard::OpaqueConstructorFuncData::value()
{
	return Core::FiatDataClass { Standard::OpaqueConstructorFuncData::symbol(), { {}, { Standard::Struct::symbol() } } };
}

FiatDataClass Standard::OpaqueConstructor::value()
{
	return Core::FiatDataClass { Standard::OpaqueConstructor::symbol(), {} };
}

FiatDataClass Standard::List::OfObject::value()
{
	return Core::FiatDataClass { Standard::List::symbol(), {} };
}

FiatDataClass Standard::Multiset::value()
{
	return Core::FiatDataClass { Standard::Multiset::symbol(), {} };
}

FiatDataClass Standard::Interface::value()
{
	return Core::FiatDataClass { Standard::Interface::symbol(), {} };
}

FiatDataClass Standard::Subsymbol::value()
{
	return Core::FiatDataClass { Standard::Subsymbol::symbol(), {} };
}

FiatDataClass Standard::InterfaceDefinition::value()	{ return Core::FiatDataClass { Standard::InterfaceDefinition::symbol(), {} }; }
FiatDataClass Standard::SymbolDefinition::value()		{ return Core::FiatDataClass { Standard::SymbolDefinition::symbol(), {} }; }

// Reflection
FiatDataClass Standard::Access::value()					{ return Core::FiatDataClass { Standard::Access::symbol(), {} }; }
FiatDataClass Standard::Apply::value()					{ return Core::FiatDataClass { Standard::Apply::symbol(), {} }; }
FiatDataClass Standard::Invoke::value()					{ return Core::FiatDataClass { Standard::Invoke::symbol(), {} }; }
FiatDataClass Standard::Literal::value()				{ return Core::FiatDataClass { Standard::Literal::symbol(), {} }; }
FiatDataClass Standard::Placeholder::value()			{ return Core::FiatDataClass { Standard::Placeholder::symbol(), {} }; }
FiatDataClass Standard::ComposeLambda::value()			{ return Core::FiatDataClass { Standard::ComposeLambda::symbol(), {} }; }
FiatDataClass Standard::ComposeList::value()			{ return Core::FiatDataClass { Standard::ComposeList::symbol(), {} }; }
FiatDataClass Standard::ComposeStruct::value()			{ return Core::FiatDataClass { Standard::ComposeStruct::symbol(), {} }; }

// Resources
FiatDataClass Standard::Uri::value()					{ return object_cast<Core::FiatDataClass>(GetStandardGlobal(symbol())); }
FiatDataClass Standard::Uuid::value()					{ return object_cast<Core::FiatDataClass>(GetStandardGlobal(symbol())); }

// Text
FiatDataClass Standard::TextCodepoint::value()			{ return Core::FiatDataClass { Standard::TextCodepoint::symbol(), {} }; }
FiatDataClass Standard::Text::value()					{ return Core::FiatDataClass { Standard::Text::symbol(), {} }; }

FiatDataClass Standard::RootObject::value()				{ return Core::FiatDataClass { Standard::RootObject::symbol(), {} }; }

FiatDataClass Standard::Nullable::OfNever::value()		{ return Core::FiatDataClass { Standard::Nullable::symbol(), {} }; }

FiatDataClass Standard::MapEntry::OfObjectOfObject::value()
{
	return Core::FiatDataClass { Standard::MapEntry::symbol(), { {}, { Standard::Struct::symbol() } } };
}
