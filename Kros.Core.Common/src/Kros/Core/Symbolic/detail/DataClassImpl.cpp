#include "DataClassImpl.hpp"

#include "Kros/Core/Symbolic/FiatDataClass.hpp"

#include "Serializers/Object.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

DataClassImpl::DataClassImpl(Object key) :
	Key(move(key))
{
	if (Key.mData.Type.GetPrimitiveType() == ObjectPrimitiveType::FiatDataClass)
	{
		auto fiatDataClass = object_cast<FiatDataClass>(Key);
		Info = fiatDataClass.GetInfo();
		String = fiatDataClass.to_string();

		if (Info.CanonicalFields.size() > 1)
			throw logic_error("Internal Kros Error: Mutliple canonical fields not yet supported.");
	}
	else if (Key.Is(DataClass::GetSymbolicType()))
		throw logic_error("Internal Kros Error: Data Classes with final data class other than FiatDataClass not yet supported.");
	else
		throw bad_cast();
}

Symbol DataClassImpl::GetCanonicalField() const
{
	const auto& canonicalFields = Info.CanonicalFields;

	if (canonicalFields.size() == 1)
		return *canonicalFields.begin();
	else if (canonicalFields.size() == 0)
		throw logic_error("Not specified canonical fields.");
	else
		throw logic_error("Internal Kros Error: Multiple canonical fields not yet supported.");
}

ObjectData DataClassImpl::ReadObjectData(array_view<uint8_t>& data, const ObjectDataMeta* meta) const
{
	ObjectData objectData { DataClass(shared_from_this()) };

	Serializer<Object>::Write(objectData.CanonicalEncoded, &objectData.Meta, Serializer<Object>::Read(data, meta));
	return objectData;
}

void DataClassImpl::Write(vector<uint8_t>& data, ObjectDataMeta* meta, ObjectDataView obj) const
{
	array_view<uint8_t> canonicalEncoded = obj.CanonicalEncoded;

	Serializer<Object>::Write(data, meta, Serializer<Object>::Read(canonicalEncoded, obj.Meta));
}
