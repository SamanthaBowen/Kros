#include <Kros/Core/Symbolic/Standard/Standard.hpp>

#include "Kros/Core/Symbolic/OpaqueProcFunc.hpp"
#include "Kros/Core/Symbolic/Expressions/Literal.hpp"
#include "Kros/Core/Symbolic/Expressions/Placeholder.hpp"

using namespace std;
using namespace Kros;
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

	SymbolDefinition DefineConstantFieldSymbol(Symbol symbol, OpaqueProcFunc function)
	{
		Expression procedureExpr = Apply { (Expression)Literal { (shared_ptr<Opaque>)move(function) }, (Expression)Placeholder(0) };

		return
			SymbolDefinition
			{
				move(symbol),
				Lambda(Placeholder(0), Invoke { procedureExpr })
			};
	}
}

Core::InterfaceDefinition Standard::definition()
{
	Core::InterfaceDefinition def { Standard::interface() };

	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Void::symbol(), Standard::Void::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Bool::symbol(), Standard::Bool::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Integer::symbol(), Standard::Integer::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::DataClass::symbol(), Standard::DataClass::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::FiatDataClass::symbol(), Standard::FiatDataClass::value()));

	// Functions and Procedures
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Lambda::symbol(), Standard::Lambda::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueProc::symbol(), Standard::OpaqueProc::value()));

	// Structures
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Struct::symbol(), Standard::Struct::value()));

	// Opaques
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::Opaque::symbol(), Standard::Opaque::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueStub::symbol(), Standard::OpaqueStub::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueClass::symbol(), Standard::OpaqueClass::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueClassInfo::symbol(), Standard::OpaqueClassInfo::value()));
	def.AddSymbolDefinition(DefineGlobalMemberSymbol(Standard::OpaqueProcFunc::symbol(), Standard::OpaqueProcFunc::value()));

	// TODO: Allow directly accessing OpaqueClassInfo.DirectBases via a OpaqueClass and OpaqueClassInfo and not just _OpaqueClassInfo.AsStruct.
	def.AddSymbolDefinition
		(
			DefineConstantFieldSymbol
			(
				Standard::OpaqueClass::Info::symbol(),
				Core::OpaqueProcFunc(&Core::OpaqueClass::GetInfo)
			)
		);

	// Collections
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

FiatDataClass Standard::DataClass::value()
{
	return Core::FiatDataClass { Standard::DataClass::symbol(), {} };
}

FiatDataClass Standard::FiatDataClass::value()
{
	return Core::FiatDataClass { Standard::FiatDataClass::symbol(), {} };
}

FiatDataClass Standard::Lambda::value()
{
	return Core::FiatDataClass { Standard::Lambda::symbol(), {} };
}

FiatDataClass Standard::OpaqueProc::value()
{
	return Core::FiatDataClass { Standard::OpaqueProc::symbol(), {} };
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

FiatDataClass Standard::OpaqueClassInfo::value()
{
	return Core::FiatDataClass { Standard::Opaque::symbol(), { Standard::OpaqueClassInfo::AsStruct::symbol() } };
}

OpaqueClass Standard::OpaqueProcFunc::value()
{
	return Core::OpaqueProcFunc::symbolic_type();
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

FiatDataClass Standard::InterfaceDefinition::value()		{ return Core::FiatDataClass { Standard::InterfaceDefinition::symbol(), {} }; }
FiatDataClass Standard::SymbolDefinition::value()			{ return Core::FiatDataClass { Standard::SymbolDefinition::symbol(), {} }; }

FiatDataClass Standard::Access::value()			{ return Core::FiatDataClass { Standard::Access::symbol(), {} }; }
FiatDataClass Standard::Apply::value()			{ return Core::FiatDataClass { Standard::Apply::symbol(), {} }; }
FiatDataClass Standard::Invoke::value()			{ return Core::FiatDataClass { Standard::Invoke::symbol(), {} }; }
FiatDataClass Standard::Literal::value()		{ return Core::FiatDataClass { Standard::Literal::symbol(), {} }; }
FiatDataClass Standard::Placeholder::value()	{ return Core::FiatDataClass { Standard::Placeholder::symbol(), {} }; }

FiatDataClass Standard::RootObject::value()
{
	return Core::FiatDataClass { Standard::RootObject::symbol(), {} };
}

FiatDataClass Standard::Nullable::OfNever::value()
{
	return Core::FiatDataClass { Standard::Nullable::symbol(), {} };
}
