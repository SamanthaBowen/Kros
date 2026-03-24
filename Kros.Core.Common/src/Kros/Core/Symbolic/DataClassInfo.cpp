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
