#ifndef Unicorn_Core_Permissions_PermissionData_hpp
#define Unicorn_Core_Permissions_PermissionData_hpp

#include <map>
#include "Unicorn/Core/Symbolic/Expressions/Literal.hpp"

namespace Unicorn
{
namespace Core
{
namespace Permissions
{
namespace detail
{
	struct PermissionData
	{
		// TODO: normalized_any
		Symbolic::Expressions::Literal Type;
		Symbolic::Expressions::Literal Subdata;
	};
}
}
}
}

#endif
