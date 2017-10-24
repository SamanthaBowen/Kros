#ifndef Unicorn_Core_Context_hpp
#define Unicorn_Core_Context_hpp

#include <memory>
#include <Unicorn/Utils/Id.hpp>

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

	namespace CurrentContext
	{
		Symbolic::Symbol GetSymbol(uint64_t index);
		uint64_t GetSymbolIndex(Symbolic::Symbol symbol);
		std::shared_ptr<Symbolic::Interface> ImportInterface(const Utils::Id &id);
		std::shared_ptr<Symbolic::Interface> ExportInterface(const Utils::Id &id);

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
