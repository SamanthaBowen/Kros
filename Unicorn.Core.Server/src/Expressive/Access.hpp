#ifndef Unicorn_Core_Access_hpp
#define Unicorn_Core_Access_hpp

#include <memory>
#include "Utils/Macros/CloneableMacros.hpp"

#include "Expression.hpp"
#include "Symbol.hpp"

namespace Unicorn
{
namespace Core
{
namespace Expressive
{
	class Expression;

	class Access :
		public Expression
	{
		public:
			Access() = delete;
			Access(const Expression &container, std::shared_ptr<Symbol> member);
			Access(Expression &&container, std::shared_ptr<Symbol> member);

			virtual bool equals(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Access);

			virtual std::string ToString() const override;
			virtual ExpressionType GetType() const override;
		private:
			std::shared_ptr<const Expression> mContainer;
			std::shared_ptr<Symbol> mMember;
	};
}
}
}

#endif
