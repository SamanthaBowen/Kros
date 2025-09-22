#ifndef Kros_Core_Symbolic_DataClassInfo_hpp
#define Kros_Core_Symbolic_DataClassInfo_hpp

#include <set>
#include <unordered_set>

#include "Symbol.hpp"

namespace Kros::Core
{
	class ConceptClass;

	struct DataClassInfo
	{
		std::set<ConceptClass> DirectConceptBases;
		std::unordered_set<Symbol> CanonicalFields;

		bool operator ==(const DataClassInfo& rhs) const;
		bool operator !=(const DataClassInfo& rhs) const;

		size_t hash_code() const;
	};

	inline bool DataClassInfo::operator ==(const DataClassInfo& rhs) const
	{
		return
			(DirectConceptBases == rhs.DirectConceptBases) and
			(CanonicalFields == rhs.CanonicalFields);
	}

	inline bool DataClassInfo::operator !=(const DataClassInfo& rhs) const
	{
		return *this != rhs;
	}

	inline size_t DataClassInfo::hash_code() const
	{
		return Utils::combined_hash(DirectConceptBases, CanonicalFields);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::DataClassInfo>
	{
		inline size_t operator ()(const Kros::Core::DataClassInfo& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "ConceptClass.hpp"

#endif
