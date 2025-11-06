#ifndef Kros_Core_Symbolic_ConceptClassInfo_hpp
#define Kros_Core_Symbolic_ConceptClassInfo_hpp

#include <set>
#include <Kros/Utils/Hash/hash.hpp>

namespace Kros::Core
{
	class ConceptClass;
	class DataClass;
	class OpaqueClass;

	struct ConceptClassInfo
	{
		std::set<ConceptClass> DirectConceptBases;
		std::set<DataClass> DirectRequiredDataBases;
		std::set<OpaqueClass> DirectRequiredOpaqueBases;
		// TODO: ? Condition;

		bool operator ==(const ConceptClassInfo& rhs) const;
		bool operator !=(const ConceptClassInfo& rhs) const;

		size_t hash_code() const;
	};

	inline bool ConceptClassInfo::operator ==(const ConceptClassInfo& rhs) const
	{
		return
			(DirectConceptBases == rhs.DirectConceptBases) and
			(DirectRequiredDataBases == rhs.DirectRequiredDataBases) and
			(DirectRequiredOpaqueBases == rhs.DirectRequiredOpaqueBases);
	}

	inline bool ConceptClassInfo::operator !=(const ConceptClassInfo& rhs) const
	{
		return *this != rhs;
	}

	inline size_t ConceptClassInfo::hash_code() const
	{
		return Utils::combined_hash(DirectConceptBases, DirectRequiredDataBases, DirectRequiredOpaqueBases);
	}
}

#include "ConceptClass.hpp"
#include "DataClass.hpp"
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueClass.hpp>

namespace std
{
	template <>
	struct hash<Kros::Core::ConceptClassInfo>
	{
		inline size_t operator ()(const Kros::Core::ConceptClassInfo& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
