#ifndef Unicorn_Core_Permissions_Permission_Set_hpp
#define Unicorn_Core_Permissions_Permission_Set_hpp

#include <unordered_set>
#include <Unicorn/Utils/poly_any.hpp>

#include "Permission.hpp"
#include "detail/PermissionData.hpp"

namespace Unicorn
{
namespace Core
{
namespace Permissions
{
	class PermissionSet
	{
		public:
			PermissionSet(const PermissionSet *superset);

			bool Verify(const Permission &permission) const;
			void Grant(const Permission &permission);
		private:
			const PermissionSet *const mSuperset;
			mutable std::unordered_map<detail::PermissionData, Utils::poly_any<Permission>> mCache;
	};
}
}
}

#endif
