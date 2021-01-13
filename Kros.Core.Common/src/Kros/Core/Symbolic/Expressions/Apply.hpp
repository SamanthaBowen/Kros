#ifndef Unicorn_Core_Symbolic_Expressions_Apply_hpp
#define Unicorn_Core_Symbolic_Expressions_Apply_hpp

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
	class Expression;

	class Apply final :
		public Expression
	{
		public:
			template <typename Stream>
			friend Stream &operator <<(Stream &&stream, const Apply &expression)
			{
				return stream << ExpressionType::Apply << *expression.mFunction << *expression.mArgument;
			}

			template <typename Stream>
			static std::shared_ptr<Apply> deserialize(Stream &stream)
			{
				auto function = Expression::deserialize(stream);
				auto argument = Expression::deserialize(stream);

				return std::make_shared<Apply>(*function, *argument);
			}

			Apply() = delete;
			Apply(const Expression &function, const Expression &argument);
			Apply(Expression &&function, Expression &&argument);
			Apply(Utils::poly_any<Expression> &&function, Utils::poly_any<Expression> &&argument);

			virtual bool equals(const Expression &other) const override;
			virtual bool less_than(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Apply);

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

			std::shared_ptr<const Expression> GetFunction() const;
			std::shared_ptr<const Expression> GetArgument() const;
		private:
			std::shared_ptr<const Expression> mFunction;
			std::shared_ptr<const Expression> mArgument;
	};

	inline std::shared_ptr<const Expression> Apply::GetFunction() const
	{
		return mFunction;
	}

	inline std::shared_ptr<const Expression> Apply::GetArgument() const
	{
		return mArgument;
	}

	template <typename Function>
	auto CurryApply(Function &&function)
	{
		return std::forward<Function>(function);
	}

	template <typename Function, typename Arg0, typename... ArgsR>
	auto CurryApply(Function &&function, Arg0 &&arg0, ArgsR &&... argsR)
	{
		return CurryApply(Apply(std::forward<Function>(function), std::forward<Arg0>(arg0)), std::forward<ArgsR>(argsR)...);
	}
}
}
}
}

#define Unicorn_Core_Symbolic_Expressions_Apply_hpp_1
#include "Expressions.hpp"

#endif
