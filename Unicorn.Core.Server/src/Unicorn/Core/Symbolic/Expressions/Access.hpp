#ifndef Unicorn_Core_Symbolic_Expressions_Access_hpp
#define Unicorn_Core_Symbolic_Expressions_Access_hpp

#include <memory>
#include <Unicorn/Utils/Macros/CloneableMacros.hpp>

#include "Expression.hpp"
#include "Unicorn/Core/Symbolic/SymbolRef.hpp"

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
				SymbolRef member;
				stream >> member;

				return std::make_shared<Access>(*container, member);
			}

			Access() = delete;
			Access(const Expression &container, const SymbolRef &member);
			Access(Expression &&container, const SymbolRef &member);

			virtual bool equals(const Expression &other) const override;
			virtual bool less_than(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Access);

			virtual Utils::Text::utf8 ToString() const override;
			virtual ExpressionType GetType() const override;

			virtual bool PatternMatches
			(
				const Expression &expression,
				std::unordered_map<SymbolRef, std::shared_ptr<const Expression>> &placeholderValues
			) const override;

			SymbolRef GetMember() const;
		private:
			std::shared_ptr<const Expression> mContainer;
			SymbolRef mMember;
	};

	inline SymbolRef Access::GetMember() const
	{
		return mMember;
	}
}
}
}
}

#define Unicorn_Core_Symbolic_Expressions_Access_hpp_1

#endif
