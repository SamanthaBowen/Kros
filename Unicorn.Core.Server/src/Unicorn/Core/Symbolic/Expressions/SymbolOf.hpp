#ifndef Unicorn_Core_Symbolic_Expressions_SymbolOf_hpp
#define Unicorn_Core_Symbolic_Expressions_SymbolOf_hpp

#include <memory>
#include <Unicorn/Utils/Macros/CloneableMacros.hpp>

#include "../Symbol.hpp"
#include "Expression.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Expressions
{
	class SymbolOf final :
		public Expression
	{
		public:
			template <typename Stream>
			friend Stream &operator <<(Stream &stream, const SymbolOf &expression)
			{
				return stream << ExpressionType::SymbolOf << expression.mSymbol;
			}

			template <typename Stream>
			static std::shared_ptr<SymbolOf> deserialize(Stream &stream)
			{
				std::shared_ptr<Symbol> symbol;
				stream >> symbol;

				return std::make_shared<SymbolOf>(symbol);
			}

			SymbolOf() = delete;
			SymbolOf(std::shared_ptr<Symbol> symbol);

			virtual bool equals(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, SymbolOf);

			virtual std::string ToString() const override;
			virtual ExpressionType GetType() const override;

			virtual bool PatternMatches
			(
				const std::shared_ptr<const Expression> &expression,
				std::unordered_map<std::shared_ptr<Symbol>, std::shared_ptr<const Expression>> &placeholderValues
			) const override;

			virtual size_t GetWriteSize() const override;
		private:
			std::shared_ptr<Symbol> mSymbol;
	};
}
}
}
}

#define Unicorn_Core_Symbolic_Expressions_SymbolOf_hpp_1
#include "Expressions.hpp"

#endif
