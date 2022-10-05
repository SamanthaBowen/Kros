#ifndef Kros_Core_Permissions_detail_PermissionSet_hpp
#define Kros_Core_Permissions_detail_PermissionSet_hpp

#include <unordered_set>
#include <Kros/Utils/Poly/poly_any.hpp>

#include "Kros/Core/Permissions/Permission.hpp"

namespace Kros::Core::detail
{
	class PermissionSet
	{
		public:
			PermissionSet(const PermissionSet *superset);

			bool Verify(const Permission &permission) const;
			void Grant(const Permission &permission);
		private:
			const PermissionSet *const mSuperset;
			mutable std::unordered_set<Utils::poly_any<Permission>> mCache;
	};
}

#endif
