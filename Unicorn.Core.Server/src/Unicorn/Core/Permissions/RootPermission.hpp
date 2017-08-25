#ifndef Unicorn_Core_Permissions_RootPermission_hpp
#define Unicorn_Core_Permissions_RootPermission_hpp

#include <utility>
#include "Permission.hpp"

namespace Unicorn
{
namespace Core
{
namespace Permissions
{
	class RootPermission :
		public Permission
	{
		public:
			virtual ~RootPermission() = default;

			virtual boost::any GetSubdata() const override;
			bool ImpliedBy(const Permission &other) const;
		private:
			virtual bool ImpliedByNonRoot(const Permission &other) const override;
	};
}
}
}

#endif
