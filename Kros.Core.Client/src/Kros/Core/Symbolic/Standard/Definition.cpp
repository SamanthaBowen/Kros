#include <Kros/Core/Symbolic/Standard/Standard.hpp>

#include <boost/uuid/nil_generator.hpp>
#include <Kros/Utils/Text/utf_view.hpp>

#include <Kros/Core/Symbolic/Function.hpp>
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
	return *ThisDomain::TryGetInterfaceDefinition(Standard::interface());
}

FiatDataClass Standard::Void::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Void::symbol()));
}

FiatDataClass Standard::Bool::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Bool::symbol()));
}

FiatDataClass Standard::Integer::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Integer::symbol()));
}

FiatConceptClass Standard::DataClass::value()
{
	return object_cast<Core::FiatConceptClass>(GetStandardGlobal(Standard::DataClass::symbol()));
}

FiatDataClass Standard::FiatConceptClass::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::FiatConceptClass::symbol()));
}

FiatDataClass Standard::FiatDataClass::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::FiatDataClass::symbol()));
}

FiatDataClass Standard::Lambda::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Lambda::symbol()));
}

FiatDataClass Standard::IntrinsicFunc::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::IntrinsicFunc::symbol()));
}

FiatDataClass Standard::ReturnProc::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::ReturnProc::symbol()));
}

Function Standard::PrivateAccess::value()
{
	return object_cast<Core::Function>(GetStandardGlobal(Standard::PrivateAccess::symbol()));
}

FiatDataClass Standard::Struct::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Struct::symbol()));
}

FiatDataClass Standard::Opaque::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Opaque::symbol()));
}

FiatDataClass Standard::OpaqueStub::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::OpaqueStub::symbol()));
}

OpaqueClass Standard::OpaqueClass::value()
{
	return Core::OpaqueClass::symbolic_type();
}

FiatDataClass Standard::OpaqueClassCreation::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::OpaqueClassCreation::symbol()));
}

FiatDataClass Standard::OpaqueClassInfo::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::OpaqueClassInfo::symbol()));
}

FiatDataClass Standard::OpaqueClassInit::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::OpaqueClassInfo::symbol()));
}

OpaqueClass Standard::OpaqueProcFunc::value()
{
	return object_cast<Core::OpaqueClass>(GetStandardGlobal(Standard::OpaqueProcFunc::symbol()));
}

FiatDataClass Standard::OpaqueProc::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::OpaqueProc::symbol()));
}

OpaqueClass Standard::OpaqueConstructorFunc::value()
{
	return object_cast<Core::OpaqueClass>(GetStandardGlobal(Standard::OpaqueConstructorFunc::symbol()));
}

FiatDataClass Standard::OpaqueConstructor::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::OpaqueConstructor::symbol()));
}

FiatDataClass Standard::List::OfObject::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::List::symbol()));
}

FiatDataClass Standard::Multiset::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Multiset::symbol()));
}

FiatDataClass Standard::Interface::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Interface::symbol()));
}

FiatDataClass Standard::Subsymbol::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Subsymbol::symbol()));
}

FiatDataClass Standard::InterfaceDefinition::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::InterfaceDefinition::symbol()));
}

FiatDataClass Standard::SymbolDefinition::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::SymbolDefinition::symbol()));
}

FiatDataClass Standard::Access::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Access::symbol()));
}

FiatDataClass Standard::Apply::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Apply::symbol()));
}

FiatDataClass Standard::Invoke::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Invoke::symbol()));
}

FiatDataClass Standard::Literal::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Literal::symbol()));
}

FiatDataClass Standard::Placeholder::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Placeholder::symbol()));
}

FiatDataClass Standard::ComposeLambda::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::ComposeLambda::symbol()));
}

FiatDataClass Standard::ComposeList::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::ComposeList::symbol()));
}

FiatDataClass Standard::ComposeStruct::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::ComposeStruct::symbol()));
}

FiatDataClass Standard::Uri::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Uri::symbol()));
}

FiatDataClass Standard::Uuid::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Uuid::symbol()));
}

FiatDataClass Standard::TextCodepoint::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::TextCodepoint::symbol()));
}

FiatDataClass Standard::Text::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Text::symbol()));
}

FiatDataClass Standard::RootObject::value()
{
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::RootObject::symbol()));
}

FiatDataClass Standard::Nullable::OfNever::value()
{
	// TODO: This is wrong. It should be evaluating nullable(never).
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::Nullable::symbol()));
}

FiatDataClass Standard::MapEntry::OfObjectOfObject::value()
{
	// TODO: This is wrong. It should be evaluating mapentry(object)(object).
	return object_cast<Core::FiatDataClass>(GetStandardGlobal(Standard::MapEntry::symbol()));
}
