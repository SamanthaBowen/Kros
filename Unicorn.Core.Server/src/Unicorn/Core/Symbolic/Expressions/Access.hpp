#ifndef Unicorn_Core_Symbolic_Expressions_Access_hpp
#define Unicorn_Core_Symbolic_Expressions_Access_hpp

#include <memory>
#include <Unicorn/Utils/Macros/CloneableMacros.hpp>

#include "Expression.hpp"
#include "Unicorn/Core/Symbolic/Symbol.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Expressions
{
	class Expression;

	class Access final :
		public Expression
	{
		public:
			template <typename Stream>
			friend Stream &operator <<(Stream &stream, const Access &expression)
			{
				return stream << ExpressionType::Access << *expression.mContainer << expression.mMember;
			}

			template <typename Stream>
			static std::shared_ptr<Access> deserialize(Stream &stream)
			{
				auto container = Expression::deserialize(stream);
				std::shared_ptr<Symbol> member;
				stream >> member;

				return std::make_shared<Access>(*container, member);
			}

			Access() = delete;
			Access(const Expression &container, std::shared_ptr<Symbol> member);
			Access(Expression &&container, std::shared_ptr<Symbol> member);

			virtual bool equals(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Access);

			virtual std::string ToString() const override;
			virtual ExpressionType GetType() const override;

			virtual bool PatternMatches
			(
				const std::shared_ptr<const Expression> &expression,
				std::unordered_map<std::shared_ptr<Symbol>, std::shared_ptr<const Expression>> &placeholderValues
			) const override;

			virtual size_t GetWriteSize() const override;
		private:
			std::shared_ptr<const Expression> mContainer;
			std::shared_ptr<Symbol> mMember;
	};
}
}
}
}

#define Unicorn_Core_Symbolic_Expressions_Access_hpp_1
#include "Expressions.hpp"

#endif
