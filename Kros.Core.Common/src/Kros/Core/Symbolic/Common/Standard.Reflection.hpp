#ifndef Kros_Core_Expressive_Common_Standard_Reflection_hpp
#define Kros_Core_Expressive_Common_Standard_Reflection_hpp

#include <memory>

#include "Standard.hpp"

namespace Kros
{
namespace Core
{
namespace Symbolic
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
