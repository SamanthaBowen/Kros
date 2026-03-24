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

#ifndef Kros_Core_Runtimes_ManagedModuleReference_hpp
#define Kros_Core_Runtimes_ManagedModuleReference_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include <Kros/Core/Misc/Id.hpp>
#include <Kros/Core/Misc/Version.hpp>

#include "ManagedModuleId.hpp"

namespace Kros::Core
{
	struct ManagedModuleReference
	{
		Id Id;
		Version Version;
		ManagedModuleVariant Variant;
		
		ManagedModuleReference(struct Id id, struct Version version, ManagedModuleVariant variant);
		ManagedModuleReference(ManagedModuleId other);
		
		bool operator ==(const ManagedModuleReference& rhs) const;
		bool operator !=(const ManagedModuleReference& rhs) const;
		
		size_t hash_code() const;
	};
	
	inline ManagedModuleReference::ManagedModuleReference(struct Id id, struct Version version, ManagedModuleVariant variant) :
		Id(std::move(id)),
		Version(std::move(version)),
		Variant(std::move(variant))
	{
	}
	
	inline ManagedModuleReference::ManagedModuleReference(ManagedModuleId other) :
		Id(std::move(other.Id)),
		Version(std::move(other.Version)),
		Variant(std::move(other.Variant))
	{
	}
	
	inline bool ManagedModuleReference::operator ==(const ManagedModuleReference& rhs) const
	{
		return
			(Id == rhs.Id) and
			(Version == rhs.Version) and
			(Variant == rhs.Variant);
	}
	
	inline bool ManagedModuleReference::operator !=(const ManagedModuleReference& rhs) const
	{
		return !(*this == rhs);
	}
	
	inline size_t ManagedModuleReference::hash_code() const
	{
		return Utils::combined_hash(Id, Version, Variant);
	}
}

#include "Kros/Core/detail/symbols.hpp"
#include <Kros/Core/Symbolic/SymbolicTraits.hpp>

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<ManagedModuleReference> :
		GeneratedDataClassSymbolicTraits
		<
			ManagedModuleReference,
			SymbolicTypeExportTraits<detail::symbols::ManagedModuleReference::symbol>,
			SymbolicTypeImportTraits<detail::symbols::ManagedModuleReference::value>,
			SymbolicCanonicalStructFieldTraits<[]() { return Subsymbol(detail::symbols::ManagedModuleReference::symbol(), "Id"); }, &ManagedModuleReference::Id>,
			SymbolicCanonicalStructFieldTraits<[]() { return Subsymbol(detail::symbols::ManagedModuleReference::symbol(), "Version"); }, &ManagedModuleReference::Version>,
			SymbolicCanonicalStructFieldTraits<[]() { return Subsymbol(detail::symbols::ManagedModuleReference::symbol(), "Variant"); }, &ManagedModuleReference::Variant>
		>
	{
	};
}

namespace std
{
	template <>
	struct hash<Kros::Core::ManagedModuleReference>
	{
		inline size_t operator ()(const Kros::Core::ManagedModuleReference& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
