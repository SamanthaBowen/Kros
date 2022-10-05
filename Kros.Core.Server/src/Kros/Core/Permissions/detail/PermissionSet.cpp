#include "PermissionSet.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

PermissionSet::PermissionSet(const PermissionSet *superset) :
	mSuperset(superset)
{
}

bool PermissionSet::Verify(const Permission &permission) const
{
	if (!mSuperset or mSuperset->Verify(permission))
	{
		if (mCache.count(permission) > 0)
			return true;
		else
		{
			for (const auto &granted : mCache)
			{
				if (permission.ImpliedBy(*granted))
				{
					mCache.insert(permission);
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
	mCache.insert(permission);
}
