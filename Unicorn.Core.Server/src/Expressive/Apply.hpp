#ifndef Unicorn_Core_Apply_hpp
#define Unicorn_Core_Apply_hpp

#include <memory>
#include "Utils/Macros/CloneableMacros.hpp"

#include "Expression.hpp"

namespace Unicorn
{
namespace Core
{
namespace Expressive
{
	class Expression;

	class Apply :
		public Expression
	{
		public:
			Apply() = delete;
			Apply(const Expression &function, const Expression &argument);
			Apply(Expression &&function, Expression &&argument);

			virtual bool equals(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Apply);

			virtual std::string ToString() const override;
			virtual ExpressionType GetType() const override;
		private:
			std::shared_ptr<const Expression> mFunction;
			std::shared_ptr<const Expression> mArgument;
	};
}
}
}

#endif
