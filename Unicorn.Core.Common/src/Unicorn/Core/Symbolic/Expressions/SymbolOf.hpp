#ifndef Unicorn_Core_Symbolic_Expressions_SymbolOf_hpp
#define Unicorn_Core_Symbolic_Expressions_SymbolOf_hpp

#include <memory>
#include <Unicorn/Utils/Macros/CloneableMacros.hpp>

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
			friend Stream &operator <<(Stream &&stream, const SymbolOf &expression)
			{
				return stream << ExpressionType::SymbolOf << expression.mSymbol;
			}

			template <typename Stream>
			static std::shared_ptr<SymbolOf> deserialize(Stream &stream)
			{
				Symbol symbol;
				stream >> symbol;

				return std::make_shared<SymbolOf>(symbol);
			}

			SymbolOf() = delete;
			explicit SymbolOf(const Symbol &symbol);

			virtual bool equals(const Expression &other) const override;
			virtual bool less_than(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, SymbolOf);

			virtual Utils::Text::utf8 ToString() const override;
			virtual ExpressionType GetType() const override;

			virtual Utils::poly_any<Expression> Substituted
			(
				const Expression &oldExpression,
				const Expression &newExpression
			) const override;

			virtual bool PatternMatches
			(
				const Expression &expression,
				std::unordered_map<Symbol, std::shared_ptr<const Expression>> &placeholderValues
			) const override;

			const Symbol &GetSymbol() const;
		private:
			Symbol mSymbol;
	};

	inline const Symbol &SymbolOf::GetSymbol() const
	{
		return mSymbol;
	}
}
}
}
}

#define Unicorn_Core_Symbolic_Expressions_SymbolOf_hpp_1
#include "Expressions.hpp"

#endif
