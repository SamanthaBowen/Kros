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
			DECLARE_CLONE_OVERRIDES(Expression, Root);

			virtual std::string ToString() const override;
			virtual ExpressionType GetType() const override;
	};
}
}
}

#endif
