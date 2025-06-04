#ifndef Kros_Core_Runtimes_ManagedModuleVariant_hpp
#define Kros_Core_Runtimes_ManagedModuleVariant_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "LowLevel/Abi.hpp"

namespace Kros::Core
{
	struct ManagedModuleVariant
	{
		static const ManagedModuleVariant Any;
		
		LowLevel::Abi Abi;
		
		bool operator ==(const ManagedModuleVariant& rhs) const;
		bool operator !=(const ManagedModuleVariant& rhs) const;
		
		size_t hash_code() const;
		
		bool IsSubsetOf(const ManagedModuleVariant& other) const;
	};
	
	inline constexpr const ManagedModuleVariant ManagedModuleVariant::Any { LowLevel::Abi::Any };
	
	inline bool ManagedModuleVariant::operator ==(const ManagedModuleVariant& rhs) const
	{
		return
			(Abi == rhs.Abi);
	}
	
	inline bool ManagedModuleVariant::operator !=(const ManagedModuleVariant& rhs) const
	{
		return !(*this == rhs);
	}
	
	inline size_t ManagedModuleVariant::hash_code() const
	{
		return Utils::combined_hash(Abi);
	}
	
	inline bool ManagedModuleVariant::IsSubsetOf(const ManagedModuleVariant& other) const
	{
		return Abi.IsSubsetOf(other.Abi);
	}
}

#include "Kros/Core/detail/symbols.hpp"
#include <Kros/Core/Symbolic/SymbolicTraits.hpp>

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<ManagedModuleVariant> :
		GeneratedDataClassSymbolicTraits
		<
			ManagedModuleVariant,
			SymbolicTypeExportTraits<detail::symbols::ManagedModuleVariant::symbol>,
			SymbolicTypeImportTraits<detail::symbols::ManagedModuleVariant::value>,
			SymbolicCanonicalStructFieldTraits<[]() { return Subsymbol(detail::symbols::ManagedModuleVariant::symbol(), "Abi"); }, &ManagedModuleVariant::Abi>
		>
	{
	};
}

#endif
