#ifndef Unicorn_Core_Expressive_Common_Standard_Math_hpp
#define Unicorn_Core_Expressive_Common_Standard_Math_hpp

#include <memory>

#include "Standard.hpp"

#define DECLARE_GLOBAL_UNARY_OPERATOR(container, x) \
	namespace x \
	{ \
		extern const std::shared_ptr<Symbol> symbol; \
		\
		inline Access expression() \
		{ \
			return container ::expression().Acs(symbol); \
		} \
		\
		inline Apply Apply(Expression &&un) \
		{ \
			return Expressive::Apply(expression(), un); \
		} \
	}

#define DECLARE_GLOBAL_BINARY_OPERATOR(container, x) \
	namespace x \
	{ \
		extern const std::shared_ptr<Symbol> symbol; \
		\
		inline Access expression() \
		{ \
			return container ::expression().Acs(symbol); \
		} \
		\
		inline Apply Apply(Expression &&left, Expression &&right) \
		{ \
			return Expressive::Apply(Expressive::Apply(expression(), left), right); \
		} \
	}

namespace Unicorn
{
namespace Core
{
namespace Expressive
{
namespace Common
{
	namespace Standard
	{
		namespace Math
		{
			extern const std::shared_ptr<Symbol> symbol;
			inline Access expression()
			{
				return Standard::expression().Acs(symbol);
			}

			DECLARE_GLOBAL_UNARY_OPERATOR(Math, Not);
			DECLARE_GLOBAL_BINARY_OPERATOR(Math, Or);
			DECLARE_GLOBAL_BINARY_OPERATOR(Math, And);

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
