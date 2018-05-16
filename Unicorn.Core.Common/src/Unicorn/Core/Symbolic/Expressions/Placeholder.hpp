#ifndef Unicorn_Core_Symbolic_Expressions_Placeholder_hpp
#define Unicorn_Core_Symbolic_Expressions_Placeholder_hpp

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
	class Placeholder final :
		public Expression
	{
		public:
			template <typename Stream>
			friend Stream &operator <<(Stream &&stream, const Placeholder &expression)
			{
				return stream << ExpressionType::Placeholder << expression.mSymbol;
			}

			template <typename Stream>
			static std::shared_ptr<Placeholder> deserialize(Stream &stream)
			{
				Symbol symbol;
				stream >> symbol;

				return std::make_shared<Placeholder>(symbol);
			}

			Placeholder() = delete;
			explicit Placeholder(const Symbol &symbol);

			virtual bool equals(const Expression &other) const override;
			virtual bool less_than(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Placeholder);

			virtual Utils::Text::utf8 ToString() const override;
			virtual ExpressionType GetType() const override;

			virtual Utils::poly_any<Expression> Substituted
			(
				const Expression &oldExpression,
				const Expression &newExpression
			) const override final;

			virtual bool PatternMatches
			(
				const Expression &expression,
				std::unordered_map<Symbol, std::shared_ptr<const Expression>> &placeholderValues
			) const override final;
		private:
			Symbol mSymbol;
	};
}
}
}
}

#define Unicorn_Core_Symbolic_Expressions_Placeholder_hpp_1
#include "Expressions.hpp"

#endif
