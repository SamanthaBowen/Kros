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
			friend Stream &operator <<(Stream &&stream, const Access &expression)
			{
				return stream << ExpressionType::Access << *expression.mContainer << expression.mMember;
			}

			template <typename Stream>
			static std::shared_ptr<Access> deserialize(Stream &stream)
			{
				auto container = Expression::deserialize(stream);
				Symbol member;
				stream >> member;

				return std::make_shared<Access>(*container, member);
			}

			Access() = delete;
			Access(const Expression &container, const Symbol &member);
			Access(Expression &&container, Symbol &&member);
			Access(Utils::poly_any<Expression> &&container, Symbol &&member);

			virtual bool equals(const Expression &other) const override;
			virtual bool less_than(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Access);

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

			const std::shared_ptr<const Expression> &GetContainer() const;
			Symbol GetMember() const;
		private:
			std::shared_ptr<const Expression> mContainer;
			Symbol mMember;
	};

	inline const std::shared_ptr<const Expression> &Access::GetContainer() const
	{
		return mContainer;
	}

	inline Symbol Access::GetMember() const
	{
		return mMember;
	}
}
}
}
}

#define Unicorn_Core_Symbolic_Expressions_Access_hpp_1
#include "Expressions.hpp"

#endif
