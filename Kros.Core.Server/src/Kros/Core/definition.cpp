#include <Kros/Core/interface.hpp>
#include <Kros/Core/detail/symbols.hpp>

#include <Kros/Core/Symbolic/Expressions/Apply.hpp>
#include <Kros/Core/Symbolic/Expressions/Literal.hpp>
#include <Kros/Core/Symbolic/Expressions/Placeholder.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>

#include "Kros/Core/Contexts/Context.hpp"
#include "Kros/Core/Domain.hpp"
#include "Kros/Core/Applications/AppInstance.hpp"
#include "Kros/Core/Runtimes/Runtime.hpp"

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

	template <typename T>
	SymbolDefinition DefineGlobalType()
	{
		return DefineGlobalMemberSymbol(T::symbol(), T::symbolic_type());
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

	InterfaceDefinition GenerateDefinition()
	{
		InterfaceDefinition def { Core::interface() };

		def.AddSymbolDefinition(DefineGlobalType<Context>());
		def.AddSymbolDefinition(DefineGlobalType<Domain>());
		def.AddSymbolDefinition(DefineGlobalType<AppInstance>());
		def.AddSymbolDefinition(DefineGlobalType<Runtime>());

		def.AddSymbolDefinition
		(
			DefineConstantFieldSymbol
			(
				Core::detail::symbols::Context::Domain::symbol(),
				OpaqueProcFunc(&Context::GetDomain)
			)
		);

		def.AddSymbolDefinition
		(
			DefineConstantFieldSymbol
			(
				Core::detail::symbols::Context::AppInstance::symbol(),
				OpaqueProcFunc(&Context::GetAppInstance)
			)
		);

		static_assert(std::is_base_of_v<Opaque, AppInstance>);
		def.AddSymbolDefinition
		(
			DefineConstantFieldSymbol
			(
				Core::detail::symbols::AppInstance::Domain::symbol(),
				OpaqueProcFunc(&AppInstance::GetDomain)
			)
		);

		def.AddSymbolDefinition
		(
			DefineConstantFieldSymbol
			(
				Core::detail::symbols::Runtime::AppInstance::symbol(),
				OpaqueProcFunc(&Runtime::GetAppInstance)
			)
		);

		def.AddSymbolDefinition
		(
			DefineGlobalMemberSymbol
			(
				Core::detail::symbols::RuntimeSetup::symbol(),
				FiatConceptClass(Core::detail::symbols::RuntimeSetup::symbol(), {})
			)
		);

		return def;
	}
}

InterfaceDefinition Core::definition()
{
	static const auto gDefinition = GenerateDefinition();

	return gDefinition;
}
