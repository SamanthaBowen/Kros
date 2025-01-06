#include "symbols.hpp"

#include "Kros/Core/interface.hpp"
#include <Kros/Core/Symbolic/Expression.hpp>
#include <Kros/Core/Symbolic/RootObject.hpp>

using namespace std;
using namespace Kros;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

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

Symbol symbols::Context::symbol()				{ return Subsymbol { Core::interface(), "Context" }; }
Symbol symbols::Context::AppInstance::symbol()	{ return Subsymbol { Context::symbol(), "AppInstance" }; }
Symbol symbols::Context::Domain::symbol()		{ return Subsymbol { Context::symbol(), "Domain" }; }
Symbol symbols::Domain::symbol()				{ return Subsymbol { Core::interface(), "Domain" }; }

Symbol symbols::AppInstance::symbol()			{ return Subsymbol { Core::interface(), "AppInstance" }; }
Symbol symbols::AppInstance::Domain::symbol()	{ return Subsymbol { AppInstance::symbol(), "Domain" }; }

Symbol symbols::Runtime::symbol()				{ return Subsymbol { Core::interface(), "Runtime" }; }
Symbol symbols::Runtime::AppInstance::symbol()	{ return Subsymbol { Runtime::symbol(), "AppInstance" }; }

Symbol symbols::RuntimeSetup::symbol()			{ return Subsymbol { Core::interface(), "RuntimeSetup" }; }

FiatConceptClass symbols::RuntimeSetup::value()
{
	object_cast<FiatConceptClass>(GetStandardGlobal(symbol()));
}
