#ifndef Unicorn_Core_Expressive_Common_Standard_Math_hpp
#define Unicorn_Core_Expressive_Common_Standard_Math_hpp

#include <memory>

#include "detail/DeclarationMacros.hpp"
#include "Standard.hpp"

namespace Unicorn
{
namespace Core
{
namespace Symbolic
{
namespace Common
{
	namespace Standard
	{
		DECLARE_STANDARD_GLOBAL_NAMESPACE(Math)
		{
			DECLARE_GLOBAL_UNARY_OPERATOR(Math, Not);
			DECLARE_GLOBAL_BINARY_OPERATOR(Math, Or);
			DECLARE_GLOBAL_BINARY_OPERATOR(Math, And);

			DECLARE_GLOBAL_BINARY_OPERATOR(Math, Equals);
			DECLARE_GLOBAL_BINARY_OPERATOR(Math, LessThan);
			DECLARE_GLOBAL_BINARY_OPERATOR(Math, GreaterThan);
			DECLARE_GLOBAL_BINARY_OPERATOR(Math, LessThanOrEquals);
			DECLARE_GLOBAL_BINARY_OPERATOR(Math, GreaterThanOrEquals);

			DECLARE_GLOBAL_BINARY_OPERATOR(Math, Plus);
			DECLARE_GLOBAL_UNARY_OPERATOR(Math, Negate);
			DECLARE_GLOBAL_BINARY_OPERATOR(Math, Minus);
			DECLARE_GLOBAL_BINARY_OPERATOR(Math, Multiply);
			DECLARE_GLOBAL_BINARY_OPERATOR(Math, Divide);
			DECLARE_GLOBAL_BINARY_OPERATOR(Math, Modulo);

			DECLARE_GLOBAL_UNARY_OPERATOR(Math, Abs);
		}
	}
}
}
}
}

#endif
