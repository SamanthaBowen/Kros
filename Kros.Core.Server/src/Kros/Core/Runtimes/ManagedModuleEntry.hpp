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

#ifndef Kros_Core_Runtimes_ManagedModuleEntry_hpp
#define Kros_Core_Runtimes_ManagedModuleEntry_hpp

#include "Kros/Core/Resources/ResourceIdentifier.hpp"

#include "ManagedModuleId.hpp"
#include "ManagedModuleInfo.hpp"

namespace Kros::Core
{
	struct ManagedModuleEntry
	{
		ManagedModuleInfo Info;
		ResourceIdentifier Location;
		
		bool operator ==(const ManagedModuleEntry& rhs) const;
		bool operator !=(const ManagedModuleEntry& rhs) const;
		
		ManagedModuleId GetId() const;
	};
	
	inline bool ManagedModuleEntry::operator ==(const ManagedModuleEntry& rhs) const
	{
		return
			(Info == rhs.Info) and
			(Location == rhs.Location);
	}
	
	inline bool ManagedModuleEntry::operator !=(const ManagedModuleEntry& rhs) const
	{
		return !(*this == rhs);
	}
	
	inline ManagedModuleId ManagedModuleEntry::GetId() const
	{
		return Info.Id;
	}
}

#endif
