#include "Permission.hpp"

#include "RootPermission.hpp"

using namespace std;
using namespace Unicorn::Core::Permissions;

bool Permission::ImpliedBy(const Permission &other) const
{
	if (dynamic_cast<const RootPermission *>(&other))
		return true;
	else
		return ImpliedByNonRoot(other);
}
