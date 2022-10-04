#include "Integers.hpp"

#include "../Serializers/Integers.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core::detail;

namespace
{
	template <typename T>
	T Read(array_view<uint8_t> data, const ObjectDataExtra* extra)
	{
		return Serializer<T>::Read(data, extra);
	}

	template <typename T>
	vector<uint8_t> Write(ObjectDataExtra* extra, const T& obj)
	{
		vector<uint8_t> data;

		Serializer<T>::Write(data, extra, obj);
		return data;
	}

	template <typename T>
	ObjectData ToObjectData(ObjectPrimitiveType type, const T& obj)
	{
		ObjectData data { type };

		Serializer<T>::Write(data.CanonicalEncoded, &data.Extra, obj);
		return data;
	}
}

uint8_t SymbolicTraits<uint8_t>::FromData(ObjectDataView data)
{
	switch (data.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
			return Read<uint8_t>(data.CanonicalEncoded, data.Extra);
		default:
			throw bad_cast();
	}
}

uint16_t SymbolicTraits<uint16_t>::FromData(ObjectDataView data)
{
	switch (data.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
			return SymbolicTraits<uint8_t>::FromData(data);
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
			return Read<uint16_t>(data.CanonicalEncoded, data.Extra);
		default:
			throw bad_cast();
	}
}

uint32_t SymbolicTraits<uint32_t>::FromData(ObjectDataView data)
{
	switch (data.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
			return SymbolicTraits<uint16_t>::FromData(data);
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt32:
			return Read<uint32_t>(data.CanonicalEncoded, data.Extra);
		default:
			throw bad_cast();
	}
}

uint64_t SymbolicTraits<uint64_t>::FromData(ObjectDataView data)
{
	switch (data.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt32:
			return SymbolicTraits<uint32_t>::FromData(data);
		case ObjectPrimitiveType::UInt63:
		case ObjectPrimitiveType::UInt64:
			return Read<uint64_t>(data.CanonicalEncoded, data.Extra);
		default:
			throw bad_cast();
	}
}

int8_t SymbolicTraits<int8_t>::FromData(ObjectDataView data)
{
	switch (data.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::Int8:
			return Read<int8_t>(data.CanonicalEncoded, data.Extra);
		default:
			throw bad_cast();
	}
}

int16_t SymbolicTraits<int16_t>::FromData(ObjectDataView data)
{
	switch (data.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::Int8:
			return SymbolicTraits<int8_t>::FromData(data);
		case ObjectPrimitiveType::UInt8:
			return Read<uint8_t>(data.CanonicalEncoded, data.Extra);
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::Int16:
			return Read<int16_t>(data.CanonicalEncoded, data.Extra);
		default:
			throw bad_cast();
	}
}

int32_t SymbolicTraits<int32_t>::FromData(ObjectDataView data)
{
	switch (data.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::Int8:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::Int16:
			return SymbolicTraits<int16_t>::FromData(data);
		case ObjectPrimitiveType::UInt16:
			return Read<uint16_t>(data.CanonicalEncoded, data.Extra);
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::Int32:
			return Read<int32_t>(data.CanonicalEncoded, data.Extra);
		default:
			throw bad_cast();
	}
}

int64_t SymbolicTraits<int64_t>::FromData(ObjectDataView data)
{
	switch (data.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::Int8:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::Int16:
		case ObjectPrimitiveType::UInt16:
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::Int32:
			return SymbolicTraits<int32_t>::FromData(data);
		case ObjectPrimitiveType::UInt32:
			return Read<uint32_t>(data.CanonicalEncoded, data.Extra);
		case ObjectPrimitiveType::UInt63:
		case ObjectPrimitiveType::Int64:
			return Read<int64_t>(data.CanonicalEncoded, data.Extra);
		default:
			throw bad_cast();
	}
}

ObjectData SymbolicTraits<uint8_t>::ToData(uint8_t obj)
{
	if (obj <= numeric_limits<int8_t>::max())
		return ToObjectData<uint8_t>(ObjectPrimitiveType::UInt7, obj);
	else
		return ToObjectData<uint8_t>(ObjectPrimitiveType::UInt8, obj);
}

ObjectData SymbolicTraits<uint16_t>::ToData(uint16_t obj)
{
	if (obj <= numeric_limits<uint8_t>::max())
		return SymbolicTraits<uint8_t>::ToData(uint8_t(obj));
	else if (obj <= numeric_limits<int16_t>::max())
		return ToObjectData<uint16_t>(ObjectPrimitiveType::UInt15, obj);
	else
		return ToObjectData<uint16_t>(ObjectPrimitiveType::UInt16, obj);
}

ObjectData SymbolicTraits<uint32_t>::ToData(uint32_t obj)
{
	if (obj <= numeric_limits<uint16_t>::max())
		return SymbolicTraits<uint16_t>::ToData(uint16_t(obj));
	else if (obj <= numeric_limits<int32_t>::max())
		return ToObjectData<uint32_t>(ObjectPrimitiveType::UInt31, obj);
	else
		return ToObjectData<uint32_t>(ObjectPrimitiveType::UInt32, obj);
}

ObjectData SymbolicTraits<uint64_t>::ToData(uint64_t obj)
{
	if (obj <= numeric_limits<uint32_t>::max())
		return SymbolicTraits<uint32_t>::ToData(uint32_t(obj));
	else if (obj <= numeric_limits<int64_t>::max())
		return ToObjectData<uint64_t>(ObjectPrimitiveType::UInt63, obj);
	else
		return ToObjectData<uint64_t>(ObjectPrimitiveType::UInt64, obj);
}

ObjectData SymbolicTraits<int8_t>::ToData(int8_t obj)
{
	if (obj < 0)
		return ToObjectData<int8_t>(ObjectPrimitiveType::Int8, obj);
	else
		return ToObjectData<int8_t>(ObjectPrimitiveType::UInt7, obj);
}

ObjectData SymbolicTraits<int16_t>::ToData(int16_t obj)
{
	if (obj < numeric_limits<int8_t>::lowest())
		return ToObjectData<int16_t>(ObjectPrimitiveType::Int16, obj);
	else if (obj < 0)
		return SymbolicTraits<int8_t>::ToData(int8_t(obj));
	else if (obj <= numeric_limits<uint8_t>::max())
		return SymbolicTraits<uint8_t>::ToData(uint8_t(obj));
	else
		return ToObjectData<int16_t>(ObjectPrimitiveType::UInt15, obj);
}

ObjectData SymbolicTraits<int32_t>::ToData(int32_t obj)
{
	if (obj < numeric_limits<int16_t>::lowest())
		return ToObjectData<int32_t>(ObjectPrimitiveType::Int32, obj);
	else if (obj < 0)
		return SymbolicTraits<int16_t>::ToData(int16_t(obj));
	else if (obj <= numeric_limits<uint16_t>::max())
		return SymbolicTraits<uint16_t>::ToData(uint16_t(obj));
	else
		return ToObjectData<int32_t>(ObjectPrimitiveType::UInt31, obj);
}

ObjectData SymbolicTraits<int64_t>::ToData(int64_t obj)
{
	if (obj < numeric_limits<int32_t>::lowest())
		return ToObjectData<int64_t>(ObjectPrimitiveType::Int64, obj);
	else if (obj < 0)
		return SymbolicTraits<int32_t>::ToData(int32_t(obj));
	else if (obj <= numeric_limits<uint32_t>::max())
		return SymbolicTraits<uint32_t>::ToData(uint32_t(obj));
	else
		return ToObjectData<int64_t>(ObjectPrimitiveType::UInt63, obj);
}
