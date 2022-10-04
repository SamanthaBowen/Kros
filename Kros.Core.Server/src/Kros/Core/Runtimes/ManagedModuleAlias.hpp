#ifndef Kros_Core_Runtimes_ManagedModuleAlias_hpp
#define Kros_Core_Runtimes_ManagedModuleAlias_hpp

#include <Kros/Utils/Math/range.hpp>

#include <Kros/Core/Misc/Id.hpp>
#include <Kros/Core/Misc/Version.hpp>

#include "ManagedModuleReference.hpp"

namespace Kros::Core
{
	struct ManagedModuleAlias
	{
		Id Id;
		Utils::range<Version> VersionRange;
		ManagedModuleVariant Variant;
		
		bool operator ==(const ManagedModuleAlias& rhs) const;
		bool operator !=(const ManagedModuleAlias& rhs) const;
		
		bool IsReferencedBy(const ManagedModuleReference& reference) const;
	};
	
	inline bool ManagedModuleAlias::operator ==(const ManagedModuleAlias& rhs) const
	{
		return
			(Id == rhs.Id) and
			(VersionRange == rhs.VersionRange) and
			(Variant == rhs.Variant);
	}
	
	inline bool ManagedModuleAlias::operator !=(const ManagedModuleAlias& rhs) const
	{
		return !(*this == rhs);
	}
	
	inline bool ManagedModuleAlias::IsReferencedBy(const ManagedModuleReference& reference) const
	{
		if (Id == reference.Id)
		{
			if (VersionRange.Contains(reference.Version))
				return Variant.IsSubsetOf(reference.Variant);
			else
				return false;
		}
		else
			return false;
	}
}

#endif
