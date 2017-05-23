#ifndef Unicorn_Core_Expressive_Common_Standard_Reflection_hpp
#define Unicorn_Core_Expressive_Common_Standard_Reflection_hpp

#include <memory>

#include "Standard.hpp"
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
		DECLARE_STANDARD_GLOBAL_NAMESPACE(Reflection)
		{
			DECLARE_GLOBAL_MEMBER(Reflection, Symbol);
			DECLARE_GLOBAL_MEMBER(Reflection, Expression);
		}
	}
}
}
}
}

#endif
