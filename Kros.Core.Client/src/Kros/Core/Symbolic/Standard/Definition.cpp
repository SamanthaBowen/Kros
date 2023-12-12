#include <Kros/Core/Symbolic/Standard/Standard.hpp>

#include <boost/uuid/nil_generator.hpp>
#include <Kros/Utils/Text/utf_view.hpp>

#include <Kros/Core/Symbolic/RootObject.hpp>

#include "Kros/Core/Context.hpp"
#include "Kros/Core/Symbolic/Expressions/Apply.hpp"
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
	static const auto standardDefinition = ThisDomain::TryGetInterfaceDefinition(Standard::interface());

	return *standardDefinition;
}

FiatDataClass Standard::Void::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Void::symbol());
}

FiatDataClass Standard::Bool::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Bool::symbol());
}

FiatDataClass Standard::Integer::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Integer::symbol());
}

FiatDataClass Standard::DataClass::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::DataClass::symbol());
}

FiatDataClass Standard::FiatDataClass::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::FiatDataClass::symbol());
}

FiatDataClass Standard::Lambda::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Lambda::symbol());
}

FiatDataClass Standard::OpaqueProc::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::OpaqueProc::symbol());
}

FiatDataClass Standard::Struct::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Struct::symbol());
}

FiatDataClass Standard::Opaque::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Opaque::symbol());
}

FiatDataClass Standard::OpaqueStub::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::OpaqueStub::symbol());
}

OpaqueClass Standard::OpaqueClass::value()
{
	return Core::OpaqueClass::symbolic_type();
}

FiatDataClass Standard::OpaqueClassInfo::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::OpaqueClassInfo::symbol());
}

OpaqueClass Standard::OpaqueProcFunc::value()
{
	return (Core::OpaqueClass)GetStandardGlobal(Standard::OpaqueProcFunc::symbol());
}

FiatDataClass Standard::Multiset::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Multiset::symbol());
}

FiatDataClass Standard::Interface::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Interface::symbol());
}

FiatDataClass Standard::Subsymbol::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Subsymbol::symbol());
}

FiatDataClass Standard::InterfaceDefinition::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::InterfaceDefinition::symbol());
}

FiatDataClass Standard::SymbolDefinition::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::SymbolDefinition::symbol());
}

FiatDataClass Standard::Access::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Access::symbol());
}

FiatDataClass Standard::Apply::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Apply::symbol());
}

FiatDataClass Standard::Invoke::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Invoke::symbol());
}

FiatDataClass Standard::Literal::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Literal::symbol());
}

FiatDataClass Standard::Placeholder::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Placeholder::symbol());
}

FiatDataClass Standard::RootObject::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::RootObject::symbol());
}

FiatDataClass Standard::Nullable::OfNever::value()
{
	return (Core::FiatDataClass)GetStandardGlobal(Standard::Nullable::symbol());
}
