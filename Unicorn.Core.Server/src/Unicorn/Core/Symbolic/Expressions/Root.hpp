#ifndef Unicorn_Core_Symbolic_Expressions_Root_hpp
#define Unicorn_Core_Symbolic_Expressions_Root_hpp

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
	class Root final :
		public Expression
	{
		public:
			template <typename Stream>
			friend Stream &operator <<(Stream &stream, const Root &expression)
			{
				return stream << ExpressionType::Root;
			}

			template <typename Stream>
			static std::shared_ptr<Root> deserialize(Stream &stream)
			{
				return std::make_shared<Root>();
			}

			virtual bool equals(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Root);

			virtual std::string ToString() const override;
			virtual ExpressionType GetType() const override;

			virtual bool PatternMatches
			(
				const std::shared_ptr<const Expression> &expression,
				std::unordered_map<std::shared_ptr<Symbol>, std::shared_ptr<const Expression>> &placeholderValues
			) const override;

			virtual size_t GetWriteSize() const override;
	};
}
}
}
}

#define Unicorn_Core_Symbolic_Expressions_Root_hpp_1
#include "Expressions.hpp"

#endif
