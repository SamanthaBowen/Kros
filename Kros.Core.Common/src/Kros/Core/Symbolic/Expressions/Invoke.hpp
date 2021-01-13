#ifndef Unicorn_Core_Symbolic_Expressions_Invoke_hpp
#define Unicorn_Core_Symbolic_Expressions_Invoke_hpp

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
	class Invoke final :
		public Expression
	{
		public:
			template <typename Stream>
			friend Stream &operator <<(Stream &&stream, const Invoke &expression)
			{
				return stream << ExpressionType::Invoke << *expression.mProcedure;
			}

			template <typename Stream>
			static std::shared_ptr<Invoke> deserialize(Stream &stream)
			{
				return std::make_shared<Invoke>(*Expression::deserialize(stream));
			}

			Invoke() = delete;
			explicit Invoke(const Expression &procedure);
			explicit Invoke(Expression &&procedure);
			explicit Invoke(Utils::poly_any<Expression> &&procedure);

			virtual bool equals(const Expression &other) const override;
			virtual bool less_than(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Invoke);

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

			const std::shared_ptr<const Expression> &GetProcedure() const;
		private:
			std::shared_ptr<const Expression> mProcedure;
	};

	inline const std::shared_ptr<const Expression> &Invoke::GetProcedure() const
	{
		return mProcedure;
	}
}
}
}
}

#define Unicorn_Core_Symbolic_Expressions_Invoke_hpp_1
#include "Expressions.hpp"

#endif
