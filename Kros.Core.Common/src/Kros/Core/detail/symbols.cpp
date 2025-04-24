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

Symbol symbols::Id::symbol()								{ return Subsymbol { Core::interface(), "Id" }; }
Symbol symbols::ReleaseStage::symbol()						{ return Subsymbol { Core::interface(), "ReleaseStage" }; }
Symbol symbols::ReleaseStage::Alpha::symbol()				{ return Subsymbol { ReleaseStage::symbol(), "Alpha" }; }
Symbol symbols::ReleaseStage::Beta::symbol()				{ return Subsymbol { ReleaseStage::symbol(), "Beta" }; }
Symbol symbols::ReleaseStage::ReleaseCandidate::symbol()	{ return Subsymbol { ReleaseStage::symbol(), "ReleaseCandidate" }; }
Symbol symbols::ReleaseStage::Release::symbol()				{ return Subsymbol { ReleaseStage::symbol(), "Release" }; }
Symbol symbols::Version::symbol()							{ return Subsymbol { Core::interface(), "Version" }; }

FiatDataClass symbols::Id::value()
{
	object_cast<FiatDataClass>(GetStandardGlobal(symbol()));
}

FiatDataClass symbols::ReleaseStage::value()
{
	object_cast<FiatDataClass>(GetStandardGlobal(symbol()));
}

FiatDataClass symbols::Version::value()
{
	object_cast<FiatDataClass>(GetStandardGlobal(symbol()));
}

Symbol symbols::AppInstance::symbol()			{ return Subsymbol { Core::interface(), "AppInstance" }; }
Symbol symbols::AppInstance::Domain::symbol()	{ return Subsymbol { AppInstance::symbol(), "Domain" }; }

Symbol symbols::Runtime::symbol()					{ return Subsymbol { Core::interface(), "Runtime" }; }
Symbol symbols::Runtime::AppInstance::symbol()		{ return Subsymbol { Runtime::symbol(), "AppInstance" }; }
Symbol symbols::RuntimeSetup::symbol()				{ return Subsymbol { Core::interface(), "RuntimeSetup" }; }
Symbol symbols::ManagedModuleReference::symbol()	{ return Subsymbol { Core::interface(), "ManagedModuleReference" }; }
Symbol symbols::ManagedModuleVariant::symbol()		{ return Subsymbol { Core::interface(), "ManagedModuleVariant" }; }

FiatConceptClass symbols::RuntimeSetup::value()
{
	object_cast<FiatConceptClass>(GetStandardGlobal(symbol()));
}

FiatDataClass symbols::ManagedModuleReference::value()
{
	object_cast<FiatDataClass>(GetStandardGlobal(symbol()));
}

FiatDataClass symbols::ManagedModuleVariant::value()
{
	object_cast<FiatDataClass>(GetStandardGlobal(symbol()));
}

Symbol symbols::LowLevel::symbol()							{ return Subsymbol { Core::interface(), "LowLevel" }; }
Symbol symbols::LowLevel::Abi::symbol()						{ return Subsymbol { symbols::LowLevel::symbol(), "Abi" }; }
Symbol symbols::LowLevel::Abi::HyphenatedTuple::symbol()	{ return Subsymbol { symbols::LowLevel::Abi::symbol(), "HyphenatedTuple" }; }

FiatDataClass symbols::LowLevel::Abi::value()
{
	object_cast<FiatDataClass>(GetStandardGlobal(symbol()));
}

Symbol symbols::Native::symbol()							{ return Subsymbol { Core::interface(), "Native" }; }
Symbol symbols::Native::GnuLinux::symbol()					{ return Subsymbol { symbols::Native::symbol(), "GnuLinux" }; }
Symbol symbols::Native::GnuLinux::RuntimeSetup::symbol()	{ return Subsymbol { symbols::Native::GnuLinux::symbol(), "RuntimeSetup" }; }

FiatDataClass symbols::Native::GnuLinux::RuntimeSetup::value()
{
	object_cast<FiatDataClass>(GetStandardGlobal(symbol()));
}
