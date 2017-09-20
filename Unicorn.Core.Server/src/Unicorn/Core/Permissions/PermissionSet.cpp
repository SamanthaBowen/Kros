#include "PermissionSet.hpp"

using namespace std;
using namespace Unicorn::Core::Permissions;

PermissionSet::PermissionSet(const PermissionSet *superset) :
	mSuperset(superset)
{
}

bool PermissionSet::Verify(const Permission &permission) const
{
	if (!mSuperset || mSuperset->Verify(permission))
	{
		if (mCache.count(permission) > 0)
			return true;
		else
		{
			for (auto &&grantedPair : mCache)
			{
				if (permission.ImpliedBy(*grantedPair.second))
				{
					mCache.emplace(permission, permission);
					return true;
				}
			}

			return false;
		}
	}
	else
		return false;
}

void PermissionSet::Grant(const Permission &permission)
{
	mCache.emplace(permission, permission);
}
