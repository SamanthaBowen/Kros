#ifndef Unicorn_Core_Expressive_Common_Standard_hpp
#define Unicorn_Core_Expressive_Common_Standard_hpp

#include <memory>

#include "../../Interface.hpp"
#include "../Expression.hpp"
#include "../Root.hpp"

#include "detail/DeclarationMacros.hpp"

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

		DECLARE_GLOBAL_NAMESPACE(Standard, Object)
		{
			DECLARE_FIELD(Type);

			namespace Equals
			{
				// TODO:
			}

			namespace Is
			{
				extern const std::shared_ptr<Symbol> symbol;
			}

			DECLARE_FIELD(Convert);
			DECLARE_FIELD(ConvertWith);
		}

		DECLARE_GLOBAL_MEMBER(Standard, Namespace);

		DECLARE_GLOBAL_NAMESPACE(Standard, Type)
		{
			DECLARE_FIELD(Instance);
			DECLARE_FIELD(InstanceWith);
			DECLARE_FIELD(Construct);
			DECLARE_FIELD(ConstructWith);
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
#include "detail/Standard.Misc.hpp"

#endif
