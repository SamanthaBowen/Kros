#ifndef Unicorn_Core_Symbolic_Expressions_ExpressionOf_hpp
#define Unicorn_Core_Symbolic_Expressions_ExpressionOf_hpp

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
	class ExpressionOf final :
		public Expression
	{
		public:
			template <typename Stream>
			friend Stream &operator <<(Stream &&stream, const ExpressionOf &expression)
			{
				return stream << ExpressionType::ExpressionOf << *expression.mExpression;
			}

			template <typename Stream>
			static std::shared_ptr<ExpressionOf> deserialize(Stream &stream)
			{
				return std::make_shared<ExpressionOf>(*Expression::deserialize(stream));
			}

			ExpressionOf() = delete;
			explicit ExpressionOf(const Expression &expression);
			explicit ExpressionOf(Expression &&expression);
			explicit ExpressionOf(Utils::poly_any<Expression> &&expression);

			virtual bool equals(const Expression &other) const override;
			virtual bool less_than(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, ExpressionOf);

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

			const std::shared_ptr<const Expression> &GetExpression() const;
		private:
			std::shared_ptr<const Expression> mExpression;
	};

	inline const std::shared_ptr<const Expression> &ExpressionOf::GetExpression() const
	{
		return mExpression;
	}
}
}
}
}

#define Unicorn_Core_Symbolic_Expressions_ExpressionOf_hpp_1
#include "Expressions.hpp"

#endif
