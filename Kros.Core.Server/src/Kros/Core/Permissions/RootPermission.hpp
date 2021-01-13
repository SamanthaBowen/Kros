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

			virtual Permission *clone() const& override;
			virtual Permission *clone() && override;
			virtual Symbolic::SymbolicObject GetCanonicalArgument() const override;
		private:
			virtual bool ImpliedByNonRoot(const Permission &other) const override;
	};
}
}
}

#endif
