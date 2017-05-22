#ifndef Unicorn_Core_Expressive_Common_Standard_hpp
#define Unicorn_Core_Expressive_Common_Standard_hpp

#include <memory>

#include "../../Interface.hpp"
#include "../Expression.hpp"
#include "../Root.hpp"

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
		extern const std::shared_ptr<Interface> symbol;
		inline Access expression()
		{
			return Root().Acs(symbol);
		}

		namespace Object
		{
			extern const std::shared_ptr<Symbol> symbol;
			inline Access expression()
			{
				return Standard::expression().Acs(symbol);
			}

			namespace Type
			{
				extern const std::shared_ptr<Symbol> symbol;
			}

			namespace Equals
			{
				// TODO:
			}

			namespace Is
			{
				extern const std::shared_ptr<Symbol> symbol;
			}
		}

		namespace Namespace
		{
			extern const std::shared_ptr<Symbol> symbol;
			inline Access expression()
			{
				return Standard::expression().Acs(symbol);
			}
		}

		namespace Type
		{
			extern const std::shared_ptr<Symbol> symbol;
			inline Access expression()
			{
				return Standard::expression().Acs(symbol);
			}

			namespace Instance
			{
				extern const std::shared_ptr<Symbol> symbol;
			}

			namespace InstanceWith
			{
				extern const std::shared_ptr<Symbol> symbol;
			}
		}

		namespace Function
		{
			extern const std::shared_ptr<Symbol> symbol;
			inline Access expression()
			{
				return Standard::expression().Acs(symbol);
			}

			inline Apply Apply(Expression &&parameterType, Expression &&resultType)
			{
				return expression().Aply(std::move(parameterType)).Aply(std::move(resultType));
			}
		}

		namespace Procedure
		{
			extern const std::shared_ptr<Symbol> symbol;
			inline Access expression()
			{
				return Standard::expression().Acs(symbol);
			}

			inline Apply Apply(Expression &&resultType)
			{
				return expression().Aply(std::move(resultType));
			}
		}
	}
}
}
}
}

#include "detail/Standard.Primitives.hpp"

#endif
