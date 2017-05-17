#ifndef Unicorn_Core_SymbolOf_hpp
#define Unicorn_Core_SymbolOf_hpp

#include <memory>
#include "Utils/Macros/CloneableMacros.hpp"

#include "Expression.hpp"
#include "Symbol.hpp"

namespace Unicorn
{
namespace Core
{
namespace Expressive
{
	class SymbolOf :
		public Expression
	{
		public:
			SymbolOf() = delete;
			SymbolOf(std::shared_ptr<Symbol> symbol);

			virtual bool equals(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, SymbolOf);

			virtual std::string ToString() const override;
			virtual ExpressionType GetType() const override;
		private:
			std::shared_ptr<Symbol> mSymbol;
	};
}
}
}

#endif
