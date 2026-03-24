/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
