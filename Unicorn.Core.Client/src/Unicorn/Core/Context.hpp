#ifndef Unicorn_Core_Context_hpp
#define Unicorn_Core_Context_hpp

#include <memory>
#include <Unicorn/Utils/Id.hpp>

#include "Unicorn/Core/Symbolic/Namespace.hpp"
#include "Unicorn/Core/Symbolic/Function.hpp"
#include "Unicorn/Core/Symbolic/Procedure.hpp"

namespace Unicorn
{
namespace Core
{
	namespace Symbolic
	{
		class Interface;
		class Symbol;
		class SymbolicObject;

		namespace Expressions
		{
			class Expression;
		}
	}

	// TODO: Turn this into a class to simplify friending?
	namespace CurrentContext
	{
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

		template <typename T>
		T Evaluate(const Symbolic::Expressions::Expression &expression);

		Symbolic::SymbolicObject EvaluateImpl(const Symbolic::Expressions::Expression &expression);
	}

	class Context
	{
		public:
			static const std::shared_ptr<Context> &GetCurrent();
	};
}
}

#include "Unicorn/Core/Symbolic/Interface.hpp"
#include "Unicorn/Core/Symbolic/Symbol.hpp"
#include "Unicorn/Core/Symbolic/SymbolicObject.hpp"

namespace Unicorn
{
namespace Core
{
	template <typename T>
	inline T CurrentContext::Evaluate(const Symbolic::Expressions::Expression &expression)
	{
		return T(EvaluateImpl(expression));
	}
}
}

#endif
