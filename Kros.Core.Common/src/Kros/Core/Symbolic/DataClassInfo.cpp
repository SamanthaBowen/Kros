#include "DataClassInfo.hpp"

using namespace std;
using namespace Kros::Core;

bool DataClassInfo::operator ==(const DataClassInfo& rhs) const
{
	return
		(MemberOverrides == rhs.MemberOverrides) and
		(DirectConceptBases == rhs.DirectConceptBases) and
		(CanonicalFields == rhs.CanonicalFields);
		// TODO: (NonBaseFieldOverrides == rhs.NonBaseFieldOverrides);
}

bool DataClassInfo::operator !=(const DataClassInfo& rhs) const
{
	return *this != rhs;
}

size_t DataClassInfo::hash_code() const
{
	// TODO: return Utils::combined_hash(MemberOverrides, DirectConceptBases, CanonicalFields, NonBaseFieldOverrides);
	return Utils::combined_hash(MemberOverrides, DirectConceptBases, CanonicalFields);
}
