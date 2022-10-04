#include <Kros/Core/interface.hpp>
#include <Kros/Core/detail/symbols.hpp>

#include <Kros/Core/Symbolic/OpaqueProcFunc.hpp>
#include <Kros/Core/Symbolic/Expressions/Apply.hpp>
#include <Kros/Core/Symbolic/Expressions/Literal.hpp>
#include <Kros/Core/Symbolic/Expressions/Placeholder.hpp>

#include "Kros/Core/Context.hpp"
#include "Kros/Core/Domain.hpp"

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

	shared_ptr<Domain> GetDomain(shared_ptr<Context> context)
	{
		return context->GetDomain();
	}

	InterfaceDefinition GenerateDefinition()
	{
		InterfaceDefinition def { Core::interface() };

		def.AddSymbolDefinition(DefineGlobalType<Context>());
		def.AddSymbolDefinition(DefineGlobalType<Domain>());

		def.AddSymbolDefinition
		(
			DefineConstantFieldSymbol
			(
				Core::detail::symbols::Context::Domain::symbol(),
				// TODO: Why does address of virtual function not do dispatch?
				//OpaqueProcFunc(&Context::GetDomain)
				OpaqueProcFunc(&::GetDomain)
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
