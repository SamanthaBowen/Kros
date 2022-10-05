#ifndef Kros_Core_Permissions_RootPermission_hpp
#define Kros_Core_Permissions_RootPermission_hpp

#include "Permission.hpp"

namespace Kros::Core
{
	class RootPermission :
		public Permission
	{
		public:
			virtual ~RootPermission() = default;
		private:
			virtual bool ImpliedByNonRoot(const Permission &other) const override;
	};
}

#endif
