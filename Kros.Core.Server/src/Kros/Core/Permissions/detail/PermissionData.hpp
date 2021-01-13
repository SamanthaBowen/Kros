#ifndef Kros_Core_Permissions_PermissionData_hpp
#define Kros_Core_Permissions_PermissionData_hpp

#include "Kros/Core/Permissions/Permission.hpp"
#include "Kros/Core/Symbolic/SymbolicCanonical.hpp"

namespace Kros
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
			// TODO: Evaluate "class<Class>.instancewith(<Canonical>)".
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
	struct hash<Kros::Core::Permissions::detail::PermissionData>
	{
		size_t operator()(const Kros::Core::Permissions::detail::PermissionData &obj) const
		{
			return std::hash<Kros::Core::Symbolic::SymbolicCanonical>()(obj.Object);
		}
	};
}

#endif
