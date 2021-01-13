#ifndef Unicorn_Core_Symbolic_Expressions_Return_hpp
#define Unicorn_Core_Symbolic_Expressions_Return_hpp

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
	class Return final :
		public Expression
	{
		public:
			template <typename Stream>
			friend Stream &operator <<(Stream &&stream, const Return &expression)
			{
				return stream << ExpressionType::Return << *expression.mValue;
			}

			template <typename Stream>
			static std::shared_ptr<Return> deserialize(Stream &stream)
			{
				return std::make_shared<Return>(*Expression::deserialize(stream));
			}

			Return() = delete;
			explicit Return(const Expression &value);
			explicit Return(Expression &&value);
			explicit Return(Utils::poly_any<Expression> &&value);

			virtual bool equals(const Expression &other) const override;
			virtual bool less_than(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Return);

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

			const std::shared_ptr<const Expression> &GetValue() const;
		private:
			std::shared_ptr<const Expression> mValue;
	};

	inline const std::shared_ptr<const Expression> &Return::GetValue() const
	{
		return mValue;
	}
}
}
}
}

#define Unicorn_Core_Symbolic_Expressions_Return_hpp_1
#include "Expressions.hpp"

#endif
