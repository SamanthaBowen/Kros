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

	inline Symbolic::Namespace CurrentContext::GetNamespace(uint64_t index)
	{
		return Context::GetCurrent()->GetNamespace(index);
	}

	inline Symbolic::Function CurrentContext::GetFunction(uint64_t index)
	{
		return Context::GetCurrent()->GetFunction(index);
	}

	inline Symbolic::Procedure CurrentContext::GetProcedure(uint64_t index)
	{
		return Context::GetCurrent()->GetProcedure(index);
	}

	inline uint64_t CurrentContext::GetNamespaceIndex(const Symbolic::Namespace &namespace_)
	{
		return Context::GetCurrent()->GetNamespaceIndex(namespace_);
	}

	inline uint64_t CurrentContext::GetFunctionIndex(const Symbolic::Function &function)
	{
		return Context::GetCurrent()->GetFunctionIndex(function);
	}

	inline uint64_t CurrentContext::GetProcedureIndex(const Symbolic::Procedure &procedure)
	{
		return Context::GetCurrent()->GetProcedureIndex(procedure);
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

	inline RemoteReference Context::GetRemoteReference(const std::shared_ptr<RemoteObject> &obj)
	{
		return obj->mRef;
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
