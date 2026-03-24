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

#include "Integers.hpp"

#include "../Serializers/Integers.hpp"
#include "Kros/Core/Symbolic/Object.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	template <typename T>
	T Read(array_view<uint8_t> data, const ObjectDataMeta* meta)
	{
		return Serializer<T>::Read(data, meta);
	}

	template <typename T>
	vector<uint8_t> Write(ObjectDataMeta* meta, const T& obj)
	{
		vector<uint8_t> data;

		Serializer<T>::Write(data, meta, obj);
		return data;
	}

	template <typename T>
	T DecodeObjectData(const ObjectData& objData)
	{
		return Read<T>(objData.CanonicalEncoded, &objData.Meta);
	}

	template <typename T>
	ObjectData EncodeObjectData(ObjectPrimitiveType type, const T& obj)
	{
		ObjectData data { type };

		Serializer<T>::Write(data.CanonicalEncoded, &data.Meta, obj);
		return data;
	}
}

bool ObjectCaster<uint8_t>::Is(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
			return true;
		default:
			return false;
	}
}

uint8_t ObjectCaster<uint8_t>::FromObject(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
			return DecodeObjectData<uint8_t>(obj.mData);
		default:
			throw bad_cast();
	}
}

bool ObjectCaster<uint16_t>::Is(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
			return true;
		default:
			throw bad_cast();
	}
}

uint16_t ObjectCaster<uint16_t>::FromObject(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
			return DecodeObjectData<uint8_t>(obj.mData);
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
			return DecodeObjectData<uint16_t>(obj.mData);
		default:
			throw bad_cast();
	}
}

bool ObjectCaster<uint32_t>::Is(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt32:
			return true;
		default:
			throw bad_cast();
	}
}

uint32_t ObjectCaster<uint32_t>::FromObject(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
			return object_cast<uint16_t>(obj);
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt32:
			return DecodeObjectData<uint32_t>(obj.mData);
		default:
			throw bad_cast();
	}
}

bool ObjectCaster<uint64_t>::Is(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt32:
		case ObjectPrimitiveType::UInt63:
		case ObjectPrimitiveType::UInt64:
			return true;
		default:
			throw bad_cast();
	}
}

uint64_t ObjectCaster<uint64_t>::FromObject(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt32:
			return object_cast<uint32_t>(obj);
		case ObjectPrimitiveType::UInt63:
		case ObjectPrimitiveType::UInt64:
			return DecodeObjectData<uint64_t>(obj.mData);
		default:
			throw bad_cast();
	}
}

bool ObjectCaster<int8_t>::Is(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::Int8:
			return true;
		default:
			return false;
	}
}

int8_t ObjectCaster<int8_t>::FromObject(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::Int8:
			return DecodeObjectData<int8_t>(obj.mData);
		default:
			throw bad_cast();
	}
}

bool ObjectCaster<int16_t>::Is(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::Int8:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::Int16:
			return true;
		default:
			return false;
	}
}

int16_t ObjectCaster<int16_t>::FromObject(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::Int8:
			return DecodeObjectData<int8_t>(obj.mData);
		case ObjectPrimitiveType::UInt8:
			return DecodeObjectData<uint8_t>(obj.mData);
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::Int16:
			return DecodeObjectData<int16_t>(obj.mData);
		default:
			throw bad_cast();
	}
}

bool ObjectCaster<int32_t>::Is(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::Int8:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::Int16:
		case ObjectPrimitiveType::UInt16:
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::Int32:
			return true;
		default:
			return false;
	}
}

int32_t ObjectCaster<int32_t>::FromObject(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::Int8:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::Int16:
			return object_cast<int16_t>(obj);
		case ObjectPrimitiveType::UInt16:
			return DecodeObjectData<uint16_t>(obj.mData);
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::Int32:
			return DecodeObjectData<int32_t>(obj.mData);
		default:
			throw bad_cast();
	}
}

bool ObjectCaster<int64_t>::Is(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::Int8:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::Int16:
		case ObjectPrimitiveType::UInt16:
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::Int32:
		case ObjectPrimitiveType::UInt32:
		case ObjectPrimitiveType::UInt63:
		case ObjectPrimitiveType::Int64:
			return true;
		default:
			return false;
	}
}

int64_t ObjectCaster<int64_t>::FromObject(const Object& obj)
{
	switch (obj.mData.Type.GetPrimitiveType())
	{
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::Int8:
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::Int16:
		case ObjectPrimitiveType::UInt16:
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::Int32:
			return object_cast<int32_t>(obj);
		case ObjectPrimitiveType::UInt32:
			return DecodeObjectData<uint32_t>(obj.mData);
		case ObjectPrimitiveType::UInt63:
		case ObjectPrimitiveType::Int64:
			return DecodeObjectData<int64_t>(obj.mData);
		default:
			throw bad_cast();
	}
}

Object ObjectCaster<uint8_t>::ToObject(uint8_t val)
{
	if (val <= numeric_limits<int8_t>::max())
		return EncodeObjectData(ObjectPrimitiveType::UInt7, val);
	else
		return EncodeObjectData(ObjectPrimitiveType::UInt8, val);
}

Object ObjectCaster<uint16_t>::ToObject(uint16_t val)
{
	if (val <= numeric_limits<uint8_t>::max())
		return Object(uint8_t(val));
	else if (val <= numeric_limits<int16_t>::max())
		return EncodeObjectData(ObjectPrimitiveType::UInt15, val);
	else
		return EncodeObjectData(ObjectPrimitiveType::UInt16, val);
}

Object ObjectCaster<uint32_t>::ToObject(uint32_t val)
{
	if (val <= numeric_limits<uint16_t>::max())
		return Object(uint16_t(val));
	else if (val <= numeric_limits<int32_t>::max())
		return EncodeObjectData(ObjectPrimitiveType::UInt31, val);
	else
		return EncodeObjectData(ObjectPrimitiveType::UInt32, val);
}

Object ObjectCaster<uint64_t>::ToObject(uint64_t val)
{
	if (val <= numeric_limits<uint32_t>::max())
		return Object(uint32_t(val));
	else if (val <= numeric_limits<int64_t>::max())
		return EncodeObjectData(ObjectPrimitiveType::UInt63, val);
	else
		return EncodeObjectData(ObjectPrimitiveType::UInt64, val);
}

Object ObjectCaster<int8_t>::ToObject(int8_t val)
{
	if (val < 0)
		return EncodeObjectData(ObjectPrimitiveType::Int8, val);
	else
		return EncodeObjectData(ObjectPrimitiveType::UInt7, val);
}

Object ObjectCaster<int16_t>::ToObject(int16_t val)
{
	if (val < numeric_limits<int8_t>::lowest())
		return EncodeObjectData(ObjectPrimitiveType::Int16, val);
	else if (val < 0)
		return Object(int8_t(val));
	else if (val <= numeric_limits<uint8_t>::max())
		return Object(uint8_t(val));
	else
		return EncodeObjectData(ObjectPrimitiveType::UInt15, val);
}

Object ObjectCaster<int32_t>::ToObject(int32_t val)
{
	if (val < numeric_limits<int16_t>::lowest())
		return EncodeObjectData(ObjectPrimitiveType::Int32, val);
	else if (val < 0)
		return Object(int16_t(val));
	else if (val <= numeric_limits<uint16_t>::max())
		return Object(uint16_t(val));
	else
		return EncodeObjectData(ObjectPrimitiveType::UInt31, val);
}

Object ObjectCaster<int64_t>::ToObject(int64_t val)
{
	if (val < numeric_limits<int32_t>::lowest())
		return EncodeObjectData(ObjectPrimitiveType::Int64, val);
	else if (val < 0)
		return Object(int32_t(val));
	else if (val <= numeric_limits<uint32_t>::max())
		return Object(uint32_t(val));
	else
		return EncodeObjectData<int64_t>(ObjectPrimitiveType::UInt63, val);
}
