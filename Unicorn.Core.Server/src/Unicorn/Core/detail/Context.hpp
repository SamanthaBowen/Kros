#ifndef Unicorn_Core_detail_Context_hpp
#define Unicorn_Core_detail_Context_hpp

#include <memory>
#include <unordered_set>
#include <Unicorn/Utils/Id.hpp>

namespace Unicorn
{
namespace Core
{
	class Context;
	class Domain;
	class Module;
	class RemoteObject;
	struct RemoteReference;
	class Session;
	class System;
	class WrapperContext;

	namespace Symbolic
	{
		class Function;
		class Interface;
		class Namespace;
		class Procedure;
		class Symbol;
		class SymbolicObject;

		namespace detail
		{
			class UniqueImpl;
		}

		namespace Expressions
		{
			class Expression;
		}
	}

	namespace CurrentContext
	{
		void Enter(std::shared_ptr<Context> &&context);
		void Exit();

		// Symbols
		Symbolic::Symbol GetSymbol(uint64_t index);
		uint64_t GetSymbolIndex(Symbolic::Symbol symbol);
		std::shared_ptr<Symbolic::Interface> ImportInterface(const Utils::Id &id);
		std::shared_ptr<Symbolic::Interface> ExportInterface(const Utils::Id &id);

		// Uniques
		Symbolic::Namespace GetNamespace(uint64_t index);
		Symbolic::Function GetFunction(uint64_t index);
		Symbolic::Procedure GetProcedure(uint64_t index);
		uint64_t GetNamespaceIndex(const Symbolic::Namespace &namespace_);
		uint64_t GetFunctionIndex(const Symbolic::Function &function);
		uint64_t GetProcedureIndex(const Symbolic::Procedure &procedure);

		// Evaluation
		Symbolic::SymbolicObject EvaluateImpl(const Symbolic::Expressions::Expression &expression);
	}

	class Context
	{
		friend class WrapperContext;

		public:
			static const std::shared_ptr<Context> &GetCurrent();

			Context() = default;
			virtual ~Context() = default;

			std::shared_ptr<System> GetSystem();
			std::shared_ptr<Session> GetSession();
			virtual std::shared_ptr<Domain> GetDomain() = 0;

			// Symbols
			virtual Symbolic::Symbol GetSymbol(uint64_t index) = 0;
			virtual uint64_t GetSymbolIndex(const Symbolic::Symbol &symbol) = 0;
			virtual std::shared_ptr<Symbolic::Interface> ImportInterface(const Utils::Id &id) = 0;
			virtual std::shared_ptr<Symbolic::Interface> ExportInterface(const Utils::Id &id) = 0;

			// Uniques
			Symbolic::Namespace GetNamespace(uint64_t index);
			Symbolic::Function GetFunction(uint64_t index);
			Symbolic::Procedure GetProcedure(uint64_t index);
			uint64_t GetNamespaceIndex(const Symbolic::Namespace &namespace_);
			uint64_t GetFunctionIndex(const Symbolic::Function &function);
			uint64_t GetProcedureIndex(const Symbolic::Procedure &procedure);

			// Evaluation
			Symbolic::SymbolicObject EvaluateImpl(const Symbolic::Expressions::Expression &expression);

			// Remote Objects
			virtual std::shared_ptr<RemoteObject> GetRemoteObject(RemoteReference ref) = 0;
			RemoteReference GetRemoteReference(const std::shared_ptr<RemoteObject> &obj);
		protected:
			// Modules
			template <typename TModule = Module>
			std::shared_ptr<TModule> GetModule(const Utils::Id &id);

			// Uniques
			virtual std::shared_ptr<Symbolic::detail::UniqueImpl> GetUnique(uint64_t index) = 0;
			virtual uint64_t GetUniqueIndex(const std::shared_ptr<Symbolic::detail::UniqueImpl> &unique) = 0;
	};
}
}

#endif
