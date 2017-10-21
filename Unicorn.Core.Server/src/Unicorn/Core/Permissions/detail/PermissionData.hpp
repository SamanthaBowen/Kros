#ifndef Unicorn_Core_Permissions_PermissionData_hpp
#define Unicorn_Core_Permissions_PermissionData_hpp

#include "Unicorn/Core/Permissions/Permission.hpp"
#include "Unicorn/Core/Symbolic/SymbolicCanonical.hpp"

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
		Symbolic::SymbolicCanonical Object;

		// Implicit Conversion
		inline PermissionData(const Permission &permission) :
			Object(permission.GetClass(), permission.GetCanonicalArgument())
		{
		}

		/*
		std::shared_ptr<Permission> GetPermission() const
		{
			// TODO: Local Evaluate "class<Class>.instancewith(<Canonical>)".
		}
		*/

		inline bool operator ==(const PermissionData &rhs) const
		{
			return Object == rhs.Object;
		}
	};
}
}
}
}

namespace std
{
	template <>
	struct hash<Unicorn::Core::Permissions::detail::PermissionData>
	{
		size_t operator()(const Unicorn::Core::Permissions::detail::PermissionData &obj) const
		{
			return std::hash<Unicorn::Core::Symbolic::SymbolicCanonical>()(obj.Object);
		}
	};
}

#endif
