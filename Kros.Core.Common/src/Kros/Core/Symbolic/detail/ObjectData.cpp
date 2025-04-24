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
	else if (Type.GetDataClass().GetInfo().CanonicalFields.count(canonicalField))
		throw logic_error("Internal Kros Error: Multiple canonical fields not yet supported.");
	else
		throw invalid_argument("Specified field is not canonical.");
}

bool ObjectData::HasFieldOverride(Symbol field) const
{
	return ObjectDataView(*this).HasFieldOverride(field);
}

Object ObjectData::GetFieldOverride(Symbol field) const
{
	return ObjectDataView(*this).GetFieldOverride(field);
}
