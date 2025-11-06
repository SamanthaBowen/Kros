#include <Kros/Core/interface.hpp>

#include "Kros/Core/Contexts/Context.hpp"

#include <Kros/Core/Symbolic/Expression.hpp>
#include <Kros/Core/Symbolic/RootObject.hpp>

using namespace std;
using namespace Kros;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	Object GetStandardGlobal(Core::Symbol symbol)
	{
		Core::Expression function = Core::Expressions::Literal { Core::definition().GetSymbolDefinition(symbol).FieldDefinition.value() };
		Core::Expression argument = Core::Expressions::Literal { Core::RootObject {} };

		return
			ThisContext::Evaluate
			(
				Core::Expressions::Apply { move(function), move(argument) }
			);
	}
}

Core::InterfaceDefinition Core::definition()
{
	return *ThisDomain::TryGetInterfaceDefinition(Core::interface());
}

FiatDataClass		symbols::Id::value()								{ return object_cast<FiatDataClass>(GetStandardGlobal(symbol())); }
FiatDataClass		symbols::ReleaseStage::value()						{ return object_cast<FiatDataClass>(GetStandardGlobal(symbol())); }
FiatDataClass		symbols::Version::value()							{ return object_cast<FiatDataClass>(GetStandardGlobal(symbol())); }
FiatDataClass		symbols::ManagedModuleReference::value()			{ return object_cast<FiatDataClass>(GetStandardGlobal(symbol())); }
FiatDataClass		symbols::ManagedModuleVariant::value()				{ return object_cast<FiatDataClass>(GetStandardGlobal(symbol())); }
FiatConceptClass	symbols::RuntimeSetup::value()						{ return object_cast<FiatConceptClass>(GetStandardGlobal(symbol())); }

FiatDataClass		symbols::LowLevel::Abi::value()						{ return object_cast<FiatDataClass>(GetStandardGlobal(symbol())); }

FiatDataClass		symbols::Native::GnuLinux::RuntimeSetup::value()	{ return object_cast<FiatDataClass>(GetStandardGlobal(symbol())); }

FiatDataClass		symbols::Intent::value()							{ return object_cast<FiatDataClass>(GetStandardGlobal(symbol())); }
FiatDataClass		symbols::IntentClass::value()						{ return object_cast<FiatDataClass>(GetStandardGlobal(symbol())); }
