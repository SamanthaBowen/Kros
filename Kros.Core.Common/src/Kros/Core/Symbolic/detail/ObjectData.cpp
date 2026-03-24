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

#include "ObjectData.hpp"

#include "Kros/Core/Symbolic/Struct.hpp"

#include "Serializers/Object.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

ObjectData::ObjectData(ObjectEncodingType type, Symbol canonicalField, Object canonicalFieldValue) :
	Type(type)
{
	if (canonicalField == Type.GetDataClass().GetPreferredCanonicalField())
		Serializer<Object>::Write(CanonicalEncoded, &Meta, canonicalFieldValue);
	else if (Type.GetDataClass().GetCanonicalFields().count(canonicalField))
		throw logic_error("Internal Kros Error: Multiple canonical fields not yet supported.");
	else
		throw invalid_argument("Specified field is not canonical.");
}

bool ObjectData::HasMemberOverride(Symbol field) const
{
	return ObjectDataView(*this).HasMemberOverride(field);
}

Object ObjectData::GetMemberOverride(Symbol field) const
{
	return ObjectDataView(*this).GetMemberOverride(field);
}
