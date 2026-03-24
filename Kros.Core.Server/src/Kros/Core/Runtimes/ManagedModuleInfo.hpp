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

#ifndef Kros_Core_Runtimes_ManagedModuleInfo_hpp
#define Kros_Core_Runtimes_ManagedModuleInfo_hpp

#include <vector>

#include "ManagedModuleId.hpp"
#include "ManagedModuleReference.hpp"
#include "ManagedModuleAlias.hpp"

namespace Kros::Core
{
	struct ManagedModuleInfo
	{
		ManagedModuleId Id;
		std::vector<ManagedModuleAlias> ExplicitAliases;
		std::vector<ManagedModuleReference> Dependencies;
		
		bool operator ==(const ManagedModuleInfo& rhs) const;
		bool operator !=(const ManagedModuleInfo& rhs) const;
		
		bool IsReferencedBy(const ManagedModuleReference& reference) const;
	};
	
	inline bool ManagedModuleInfo::operator ==(const ManagedModuleInfo& rhs) const
	{
		return
			(Id == rhs.Id) and
			(ExplicitAliases == rhs.ExplicitAliases) and
			(Dependencies == rhs.Dependencies);
	}
	
	inline bool ManagedModuleInfo::operator !=(const ManagedModuleInfo& rhs) const
	{
		return !(*this == rhs);
	}
	
	inline bool ManagedModuleInfo::IsReferencedBy(const ManagedModuleReference& reference) const
	{
		if (ManagedModuleReference(Id) == reference)
			return true;
		else
		{
			for (const auto& alias : ExplicitAliases)
			{
				if (alias.IsReferencedBy(reference))
					return true;
			}
			
			return false;
		}
	}
}

#endif
