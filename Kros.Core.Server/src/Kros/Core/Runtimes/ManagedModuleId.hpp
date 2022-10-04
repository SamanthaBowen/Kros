#ifndef Kros_Core_Runtimes_ManagedModuleId_hpp
#define Kros_Core_Runtimes_ManagedModuleId_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include <Kros/Core/Misc/Id.hpp>
#include <Kros/Core/Misc/Version.hpp>

#include "ManagedModuleVariant.hpp"

namespace Kros::Core
{
	struct ManagedModuleId
	{
		Id Id;
		Version Version;
		ManagedModuleVariant Variant;
		
		bool operator ==(const ManagedModuleId& rhs) const;
		bool operator !=(const ManagedModuleId& rhs) const;
		
		size_t hash_code() const;
	};
	
	inline bool ManagedModuleId::operator ==(const ManagedModuleId& rhs) const
	{
		return
			(Id == rhs.Id) and
			(Version == rhs.Version) and
			(Variant == rhs.Variant);
	}
	
	inline bool ManagedModuleId::operator !=(const ManagedModuleId& rhs) const
	{
		return !(*this == rhs);
	}
	
	inline size_t ManagedModuleId::hash_code() const
	{
		return Utils::combined_hash(Id, Version, Variant);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::ManagedModuleId>
	{
		inline size_t operator ()(const Kros::Core::ManagedModuleId& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
