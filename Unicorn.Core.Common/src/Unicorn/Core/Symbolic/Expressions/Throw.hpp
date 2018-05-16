#ifndef Unicorn_Core_Symbolic_Expressions_Throw_hpp
#define Unicorn_Core_Symbolic_Expressions_Throw_hpp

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
	class Throw final :
		public Expression
	{
		public:
			template <typename Stream>
			friend Stream &operator <<(Stream &&stream, const Throw &expression)
			{
				return stream << ExpressionType::Throw << *expression.mException;
			}

			template <typename Stream>
			static std::shared_ptr<Throw> deserialize(Stream &stream)
			{
				return std::make_shared<Throw>(*Expression::deserialize(stream));
			}

			Throw() = delete;
			explicit Throw(const Expression &exception);
			explicit Throw(Expression &&exception);
			explicit Throw(Utils::poly_any<Expression> &&exception);

			virtual bool equals(const Expression &other) const override;
			virtual bool less_than(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Throw);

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

			const std::shared_ptr<const Expression> &GetException() const;
		private:
			std::shared_ptr<const Expression> mException;
	};

	inline const std::shared_ptr<const Expression> &Throw::GetException() const
	{
		return mException;
	}
}
}
}
}

#define Unicorn_Core_Symbolic_Expressions_Throw_hpp_1
#include "Expressions.hpp"

#endif
