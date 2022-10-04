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
