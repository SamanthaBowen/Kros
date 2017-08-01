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
			friend Stream &operator <<(Stream &stream, const Apply &expression)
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

			virtual bool equals(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Apply);

			virtual std::string ToString() const override;
			virtual ExpressionType GetType() const override;

			virtual bool PatternMatches
			(
				const std::shared_ptr<const Expression> &expression,
				std::unordered_map<std::shared_ptr<Symbol>, std::shared_ptr<const Expression>> &placeholderValues
			) const override;

			virtual size_t GetWriteSize() const override;
		private:
			std::shared_ptr<const Expression> mFunction;
			std::shared_ptr<const Expression> mArgument;
	};
}
}
}
}

#define Unicorn_Core_Symbolic_Expressions_Apply_hpp_1
#include "Expressions.hpp"

#endif
