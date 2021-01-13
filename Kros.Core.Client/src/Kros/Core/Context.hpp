#ifndef Kros_Core_Context_hpp
#define Kros_Core_Context_hpp

#include <memory>
#include <Kros/Utils/Id.hpp>

#include "Kros/Core/Symbolic/Namespace.hpp"
#include "Kros/Core/Symbolic/Function.hpp"
#include "Kros/Core/Symbolic/Procedure.hpp"

namespace Kros
{
namespace Core
{
	class RemoteObject;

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

		// Evaluation
		template <typename T>
		T Evaluate(const Symbolic::Expressions::Expression &expression);

		Symbolic::SymbolicObject EvaluateImpl(const Symbolic::Expressions::Expression &expression);

		// Remote Objects
		std::shared_ptr<RemoteObject> GetRemoteObject(RemoteReference reference);
		RemoteReference GetRemoteReference(const std::shared_ptr<RemoteObject> &object);
	}

	class Context
	{
		public:
			static const std::shared_ptr<Context> &GetCurrent();
	};
}
}

#include "RemoteObject.hpp"
#include "Kros/Core/Symbolic/Interface.hpp"
#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/SymbolicObject.hpp"

namespace Kros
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
