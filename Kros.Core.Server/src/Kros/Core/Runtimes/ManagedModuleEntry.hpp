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
