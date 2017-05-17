#ifndef Unicorn_Core_Root_hpp
#define Unicorn_Core_Root_hpp

#include "Utils/Macros/CloneableMacros.hpp"
#include "Expression.hpp"

namespace Unicorn
{
namespace Core
{
namespace Expressive
{
	class Root :
		public Expression
	{
		public:
			virtual bool equals(const Expression &other) const override;
			virtual std::size_t hash_code() const override;

			DECLARE_CLONE_OVERRIDES(Expression, Root);

			virtual std::string ToString() const override;
			virtual ExpressionType GetType() const override;
	};
}
}
}

#endif
