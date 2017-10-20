#ifndef Unicorn_Core_Context_hpp
#define Unicorn_Core_Context_hpp

#include "RemoteObject.hpp"
#include "Unicorn/Core/Symbolic/Symbol.hpp"
#include "Unicorn/Core/Symbolic/SymbolicObject.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Expression.hpp"
#include "Unicorn/Core/Symbolic/Exceptions/BadEvaluation.hpp"

namespace Unicorn
{
namespace Core
{
	class Domain;
	class Module;
	class Session;
	class System;

	namespace CurrentContext
	{
		void Enter(std::shared_ptr<Context> &&context);
		void Exit();

		Symbolic::Symbol GetSymbol(uint64_t index);
		uint64_t GetSymbolIndex(Symbolic::Symbol symbol);
		std::shared_ptr<Symbolic::Interface> ImportInterface(const Utils::Id &id);
		std::shared_ptr<Symbolic::Interface> ExportInterface(const Utils::Id &id);
		Symbolic::SymbolicObject EvaluateImpl(const Symbolic::Expressions::Expression &expression);
	}

	class Context
	{
		public:
			static const std::shared_ptr<Context> &GetCurrent();

			Context() = default;
			virtual ~Context() = default;

			std::shared_ptr<System> GetSystem();
			std::shared_ptr<Session> GetSession();
			virtual std::shared_ptr<Domain> GetDomain() = 0;

			// Symbolic
			virtual Symbolic::Symbol GetSymbol(uint64_t index) = 0;
			virtual uint64_t GetSymbolIndex(const Symbolic::Symbol &symbol) = 0;
			virtual std::shared_ptr<Symbolic::Interface> ImportInterface(const Utils::Id &id) = 0;
			virtual std::shared_ptr<Symbolic::Interface> ExportInterface(const Utils::Id &id) = 0;
			Symbolic::SymbolicObject EvaluateImpl(const Symbolic::Expressions::Expression &expression);

			// Remote Objects
			virtual std::shared_ptr<RemoteObject> GetRemoteObject(RemoteReference ref) = 0;
			RemoteReference GetRemoteReference(const std::shared_ptr<RemoteObject> &obj);
		protected:
			template <typename TModule = Module>
			std::shared_ptr<TModule> GetModule(const Utils::Id &id);
	};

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
