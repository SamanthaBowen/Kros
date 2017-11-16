#ifndef Unicorn_Core_Context_hpp
#define Unicorn_Core_Context_hpp

#include "RemoteObject.hpp"
#include "Unicorn/Core/Symbolic/Symbol.hpp"
#include "Unicorn/Core/Symbolic/SymbolicObject.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Expression.hpp"
#include "Unicorn/Core/Symbolic/Exceptions/BadEvaluation.hpp"

#include "detail/Context.hpp"

namespace Unicorn
{
namespace Core
{
	inline Symbolic::Symbol CurrentContext::GetSymbol(uint64_t index)
	{
		return Context::GetCurrent()->GetSymbol(index);
	}

	inline uint64_t CurrentContext::GetSymbolIndex(Symbolic::Symbol symbol)
	{
		return Context::GetCurrent()->GetSymbolIndex(symbol);
	}

	inline std::shared_ptr<Symbolic::Interface> CurrentContext::ImportInterface(const Utils::Id &id)
	{
		return Context::GetCurrent()->ImportInterface(id);
	}

	inline std::shared_ptr<Symbolic::Interface> CurrentContext::ExportInterface(const Utils::Id &id)
	{
		return Context::GetCurrent()->ExportInterface(id);
	}

	inline Symbolic::SymbolicObject CurrentContext::EvaluateImpl(const Symbolic::Expressions::Expression &expression)
	{
		return Context::GetCurrent()->EvaluateImpl(expression);
	}
}
}

#include "Domain.hpp"

namespace Unicorn
{
namespace Core
{
	inline std::shared_ptr<System> Context::GetSystem()
	{
		auto domain = GetDomain();

		return domain ? domain->GetSystem() : nullptr;
	}

	inline std::shared_ptr<Session> Context::GetSession()
	{
		auto domain = GetDomain();

		return domain ? domain->GetSession() : nullptr;
	}

	template <typename TModule>
	std::shared_ptr<TModule> Context::GetModule(const Utils::Id &id)
	{
		return std::static_pointer_cast<TModule>(GetDomain()->GetModule(id));
	}
}
}

#include "Module.hpp"
#include "Session.hpp"
#include "System.hpp"

#endif
