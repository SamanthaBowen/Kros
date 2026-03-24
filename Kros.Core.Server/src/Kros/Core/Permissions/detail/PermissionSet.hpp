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
