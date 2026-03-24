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

#include "ObjectEncodingType.hpp"

#include <boost/uuid/uuid.hpp>

#include "Kros/Core/Symbolic/Standard/Standard.hpp"

// Fiat Objects
#include "Kros/Core/Symbolic/FiatConceptClass.hpp"
#include "Kros/Core/Symbolic/FiatDataClass.hpp"

// Functions and Procedures
#include "Kros/Core/Symbolic/Lambda.hpp"
#include "Kros/Core/Symbolic/IntrinsicFuncs.hpp"
#include "Kros/Core/Symbolic/IntrinsicProcs.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueProc.hpp"

#include "Kros/Core/Symbolic/Struct.hpp"
#include "Kros/Core/Symbolic/Interface.hpp"
#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/InterfaceDefinition.hpp"
#include "Kros/Core/Symbolic/RootObject.hpp"
#include "Kros/Core/Symbolic/Void.hpp"
#include "Kros/Core/Symbolic/Expressions/Access.hpp"
#include "Kros/Core/Symbolic/Expressions/Apply.hpp"
#include "Kros/Core/Symbolic/Expressions/Literal.hpp"
#include "Kros/Core/Symbolic/Expressions/Placeholder.hpp"

#include "Kros/Core/Symbolic/detail/Set.hpp"

#include "Serializer.hpp"
#include "ObjectDataView.hpp"

using namespace std;
using namespace boost::uuids;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::Expressions;
using namespace Kros::Core::detail;

ObjectEncodingType Serializer<ObjectEncodingType>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	const auto primitiveType = Serializer<ObjectPrimitiveType>::Read(data, meta);

	if (primitiveType == ObjectPrimitiveType::CustomFiatDataClass)
		return ObjectEncodingType(in_place_type<FiatDataClass>, Serializer<FiatDataClass>::Read(data, meta));
	else if (primitiveType == ObjectPrimitiveType::CustomOtherDataClass)
		return ObjectEncodingType(in_place_type<DataClass>, object_cast<DataClass>(Serializer<Object>::Read(data, meta)));
	else
		return primitiveType;
}

void Serializer<ObjectEncodingType>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const ObjectEncodingType& obj)
{
	const auto primitiveType = obj.GetPrimitiveType();

	Serializer<ObjectPrimitiveType>::Write(data, meta, primitiveType);

	if (primitiveType == ObjectPrimitiveType::CustomFiatDataClass)
		Serializer<FiatDataClass>::Write(data, meta, FiatDataClass(obj.GetDataClass()));
	else if (primitiveType == ObjectPrimitiveType::CustomOtherDataClass)
		Serializer<Object>::Write(data, meta, obj.GetDataClass());
}

ObjectEncodingType::ObjectEncodingType(ObjectPrimitiveType other) :
	mValue(other)
{
}

ObjectEncodingType::ObjectEncodingType(FiatDataClass other)
{
	// TODO: other.mImpl->EncodingType

	if (other == Standard::Nullable::OfNever::value())
		mValue = ObjectPrimitiveType::Null;
	else if (other == Standard::Void::value())
		mValue = ObjectPrimitiveType::Void;
	else if (other == Standard::Bool::value())
		mValue = ObjectPrimitiveType::Bool;
	else if (other == Standard::FiatConceptClass::value())
		mValue = ObjectPrimitiveType::FiatConceptClass;
	else if (other == Standard::FiatDataClass::value())
		mValue = ObjectPrimitiveType::FiatDataClass;

	// Functions and Procedures
	else if (other == Standard::IntrinsicFunc::value())
		mValue = ObjectPrimitiveType::IntrinsicFunc;

	// Structures
	else if (other == Standard::Struct::value())
		mValue = ObjectPrimitiveType::Struct;

	// Opaques
	else if (other == Standard::Opaque::value())
		mValue = ObjectPrimitiveType::Opaque;
	else if (other == Standard::OpaqueStub::value())
		mValue = ObjectPrimitiveType::OpaqueStub;
	else if (other == Standard::OpaqueClassInfo::value())
		mValue = ObjectPrimitiveType::OpaqueClassInfo;
	else if (other == Standard::OpaqueProc::value())
		mValue = ObjectPrimitiveType::OpaqueProc;

	// Collections
	else if (other == Standard::List::OfObject::value())
		mValue = ObjectPrimitiveType::List;
	else if (other == Standard::Multiset::value())
		mValue = ObjectPrimitiveType::Multiset;

	// Reflection
	else if (other == Standard::Interface::value())
		mValue = ObjectPrimitiveType::Interface;
	else if (other == Standard::Subsymbol::value())
		mValue = ObjectPrimitiveType::Subsymbol;
	else if (other == Standard::InterfaceDefinition::value())
		mValue = ObjectPrimitiveType::InterfaceDefinition;
	else if (other == Standard::SymbolDefinition::value())
		mValue = ObjectPrimitiveType::SymbolDefinition;

	// Resources
	else if (other == Standard::Uuid::value())
		mValue = ObjectPrimitiveType::Uuid;

	// Text
	else if (other == Standard::TextCodepoint::value())
		mValue = ObjectPrimitiveType::TextCodepoint;
	else if (other == Standard::Text::value())
		mValue = ObjectPrimitiveType::Text;

	// Misc
	else if (other == Standard::RootObject::value())
		mValue = ObjectPrimitiveType::RootObject;
	else if (other == Standard::Nullable::OfNever::value())
		mValue = ObjectPrimitiveType::Null;
	else if (other == Standard::MapEntry::OfObjectOfObject::value())
		mValue = ObjectPrimitiveType::MapEntry;
	else
		mValue = move(other);
}

ObjectEncodingType::ObjectEncodingType(DataClass other)
{
	// TODO: other.mImpl->EncodingType

	if (other.IsFiatDataClass())
		mValue = FiatDataClass(move(other));
	else
		mValue = move(other);
}

ObjectEncodingType::ObjectEncodingType(in_place_type_t<FiatDataClass> tag, FiatDataClass other) :
	mValue(in_place_type<FiatDataClass>, move(other))
{
}

ObjectEncodingType::ObjectEncodingType(in_place_type_t<DataClass> tag, DataClass value) :
	mValue(in_place_type<DataClass>, move(value))
{
}

size_t ObjectEncodingType::hash_code() const
{
	return std::hash<decltype(mValue)>()(mValue);
}

bool ObjectEncodingType::GetIsPrimitiveType() const
{
	return get_if<ObjectPrimitiveType>(&mValue);
}

ObjectPrimitiveType ObjectEncodingType::GetPrimitiveType() const
{
	if (auto primitiveType = get_if<ObjectPrimitiveType>(&mValue))
		return *primitiveType;
	else if (auto fiatDataClass = get_if<FiatDataClass>(&mValue))
		return ObjectPrimitiveType::CustomFiatDataClass;
	else if (auto dataClass = get_if<DataClass>(&mValue))
		return ObjectPrimitiveType::CustomOtherDataClass;

	throw logic_error("Internal Kros Error: Invalid Variant");
}

DataClass ObjectEncodingType::GetDataClass() const
{
	if (auto primitiveType = get_if<ObjectPrimitiveType>(&mValue))
	{
		switch (*primitiveType)
		{
			// Basic
			case ObjectPrimitiveType::Null:
				return Standard::Nullable::OfNever::value();
			case ObjectPrimitiveType::Void:
				return Standard::Void::value();
			case ObjectPrimitiveType::Bool:
				return Standard::Bool::value();
			// Integers
			case ObjectPrimitiveType::UInt7:
			case ObjectPrimitiveType::UInt15:
			case ObjectPrimitiveType::UInt31:
			case ObjectPrimitiveType::UInt63:
			case ObjectPrimitiveType::UInt8:
			case ObjectPrimitiveType::UInt16:
			case ObjectPrimitiveType::UInt32:
			case ObjectPrimitiveType::UInt64:
			case ObjectPrimitiveType::Int8:
			case ObjectPrimitiveType::Int16:
			case ObjectPrimitiveType::Int32:
			case ObjectPrimitiveType::Int64:
			case ObjectPrimitiveType::ExtendedInteger:
				return Standard::Integer::value();
			// Fiat Objects
			case ObjectPrimitiveType::FiatConceptClass:
				return Standard::FiatConceptClass::value();
			case ObjectPrimitiveType::FiatDataClass:
				return Standard::FiatDataClass::value();
			// Functions and Procedures
			case ObjectPrimitiveType::IntrinsicFunc:
				return Standard::IntrinsicFunc::value();
			// Structures
			case ObjectPrimitiveType::Struct:
				return Standard::Struct::value();
			// Opaques
			case ObjectPrimitiveType::Opaque:
				return Standard::Opaque::value();
			case ObjectPrimitiveType::OpaqueStub:
				return Standard::OpaqueStub::value();
			case ObjectPrimitiveType::OpaqueClassInfo:
				return Standard::OpaqueClassInfo::value();
			case ObjectPrimitiveType::OpaqueProc:
				return Standard::OpaqueProc::value();
			// Collections
			case ObjectPrimitiveType::List:
				return Standard::List::OfObject::value();
			case ObjectPrimitiveType::Multiset:
				return Standard::Multiset::value();
			// Reflection
			case ObjectPrimitiveType::Interface:
				return Standard::Interface::value();
			case ObjectPrimitiveType::Subsymbol:
				return Standard::Subsymbol::value();
			case ObjectPrimitiveType::InterfaceDefinition:
				return Standard::InterfaceDefinition::value();
			case ObjectPrimitiveType::SymbolDefinition:
				return Standard::SymbolDefinition::value();
			// Resources
			case ObjectPrimitiveType::Uuid:
				return Standard::Uuid::value();
			// Text
			case ObjectPrimitiveType::TextCodepoint:
				return Standard::TextCodepoint::value();
			case ObjectPrimitiveType::Text:
				return Standard::Text::value();
			// Misc
			case ObjectPrimitiveType::RootObject:
				return Standard::RootObject::value();
			case ObjectPrimitiveType::MapEntry:
				return Standard::MapEntry::OfObjectOfObject::value();
			// Custom
			case ObjectPrimitiveType::CustomFiatDataClass:
			case ObjectPrimitiveType::CustomOtherDataClass:
				throw logic_error("Internal Kros Error: Invalid Type Value State");
		}
	}
	else if (auto fiatDataClass = get_if<FiatDataClass>(&mValue))
		return *fiatDataClass;
	else if (auto dataClass = get_if<DataClass>(&mValue))
		return *dataClass;

	throw logic_error("Internal Kros Error: Invalid Variant");
}

namespace
{
	template <typename T>
	ObjectData ReadObjectDataPrimitive(ObjectPrimitiveType type, array_view<uint8_t>& data, const ObjectDataMeta* meta)
	{
		// We reserialize so that we can normalize the way it's encoded.
		vector<uint8_t> outCanonicalEncoded;
		ObjectDataMeta outMeta;
		Serializer<T>::Write(outCanonicalEncoded, &outMeta, Serializer<T>::Read(data, meta));

		return ObjectData(type, move(outCanonicalEncoded), move(outMeta));
	}

	template <typename T>
	void WritePrimitive(vector<uint8_t>& data, ObjectDataMeta* meta, ObjectDataView obj)
	{
		{
			array_view<uint8_t> canonicalEncoded = obj.CanonicalEncoded;
			Serializer<T>::Skip(canonicalEncoded, nullptr, meta);
		}

		data.insert(data.end(), obj.CanonicalEncoded.begin(), obj.CanonicalEncoded.end());
	}
}

void ObjectEncodingType::SkipObjectData(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta) const
{
	// TODO: Optimize instead of just reading and discarding the non-meta data.
	if (outMeta)
		outMeta->Add(ReadObjectData(data, meta).Meta);
	else
		ReadObjectData(data, meta);
}

ObjectData ObjectEncodingType::ReadObjectData(array_view<uint8_t>& data, const ObjectDataMeta* meta) const
{
	auto primitiveType = GetPrimitiveType();

	switch (primitiveType)
	{
		// Basic
		case ObjectPrimitiveType::Null:
			return ReadObjectDataPrimitive<nullptr_t>(primitiveType, data, meta);
		case ObjectPrimitiveType::Void:
			return ReadObjectDataPrimitive<Void>(primitiveType, data, meta);
		case ObjectPrimitiveType::Bool:
			return ReadObjectDataPrimitive<bool>(primitiveType, data, meta);
		// Integers
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
			return ReadObjectDataPrimitive<uint8_t>(primitiveType, data, meta);
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
			return ReadObjectDataPrimitive<uint16_t>(primitiveType, data, meta);
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt32:
			return ReadObjectDataPrimitive<uint32_t>(primitiveType, data, meta);
		case ObjectPrimitiveType::UInt63:
		case ObjectPrimitiveType::UInt64:
			return ReadObjectDataPrimitive<uint64_t>(primitiveType, data, meta);
		case ObjectPrimitiveType::Int8:
			return ReadObjectDataPrimitive<int8_t>(primitiveType, data, meta);
		case ObjectPrimitiveType::Int16:
			return ReadObjectDataPrimitive<int16_t>(primitiveType, data, meta);
		case ObjectPrimitiveType::Int32:
			return ReadObjectDataPrimitive<int32_t>(primitiveType, data, meta);
		case ObjectPrimitiveType::Int64:
			return ReadObjectDataPrimitive<int64_t>(primitiveType, data, meta);
		// TODO: case ObjectPrimitiveType::ExtendedInteger:
		// Fiat Objects
		case ObjectPrimitiveType::FiatConceptClass:
			return ReadObjectDataPrimitive<FiatConceptClass>(primitiveType, data, meta);
		case ObjectPrimitiveType::FiatDataClass:
			return ReadObjectDataPrimitive<FiatDataClass>(primitiveType, data, meta);
		// Functions and Procedures
		case ObjectPrimitiveType::IntrinsicFunc:
			return ReadObjectDataPrimitive<IntrinsicFunc>(primitiveType, data, meta);
		// Structures
		case ObjectPrimitiveType::Struct:
			return ReadObjectDataPrimitive<Struct>(primitiveType, data, meta);
		// Opaques
		case ObjectPrimitiveType::Opaque:
			return ReadObjectDataPrimitive<OpaqueAccess>(primitiveType, data, meta);
		case ObjectPrimitiveType::OpaqueStub:
			return ReadObjectDataPrimitive<OpaqueStub>(primitiveType, data, meta);
		case ObjectPrimitiveType::OpaqueClassInfo:
			return ReadObjectDataPrimitive<OpaqueClassInfo>(primitiveType, data, meta);
		case ObjectPrimitiveType::OpaqueProc:
			return ReadObjectDataPrimitive<OpaqueProc>(primitiveType, data, meta);
		// Collections
		case ObjectPrimitiveType::List:
			return ReadObjectDataPrimitive<vector<Object>>(primitiveType, data, meta);
		case ObjectPrimitiveType::Multiset:
			return ReadObjectDataPrimitive<Multiset<Object>>(primitiveType, data, meta);
		// Reflection
		case ObjectPrimitiveType::Interface:
			return ReadObjectDataPrimitive<Interface>(primitiveType, data, meta);
		case ObjectPrimitiveType::Subsymbol:
			return ReadObjectDataPrimitive<Subsymbol>(primitiveType, data, meta);
		case ObjectPrimitiveType::InterfaceDefinition:
			return ReadObjectDataPrimitive<InterfaceDefinition>(primitiveType, data, meta);
		case ObjectPrimitiveType::SymbolDefinition:
			return ReadObjectDataPrimitive<SymbolDefinition>(primitiveType, data, meta);
		// Resources
		case ObjectPrimitiveType::Uuid:
			return ReadObjectDataPrimitive<uuid>(primitiveType, data, meta);
		// Misc
		case ObjectPrimitiveType::RootObject:
			return ReadObjectDataPrimitive<RootObject>(primitiveType, data, meta);
		case ObjectPrimitiveType::MapEntry:
			return ReadObjectDataPrimitive<MapEntry<Object, Object>>(primitiveType, data, meta);
		// Custom
		case ObjectPrimitiveType::CustomFiatDataClass:
		case ObjectPrimitiveType::CustomOtherDataClass:
		{
			const auto dataClass = GetDataClass();
			return ObjectData(*this, dataClass.GetPreferredCanonicalField(), Serializer<Object>::Read(data, meta));
		}
	}

	throw logic_error("Internal Kros Error: Invalid Enum Value");
}

void ObjectEncodingType::Write(vector<uint8_t>& data, ObjectDataMeta* meta, ObjectDataView obj) const
{
	switch (GetPrimitiveType())
	{
		// Basic
		case ObjectPrimitiveType::Null:
			return WritePrimitive<nullptr_t>(data, meta, obj);
		case ObjectPrimitiveType::Void:
			return WritePrimitive<Void>(data, meta, obj);
		case ObjectPrimitiveType::Bool:
			return WritePrimitive<bool>(data, meta, obj);
		// Integers
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
			return WritePrimitive<uint8_t>(data, meta, obj);
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
			return WritePrimitive<uint16_t>(data, meta, obj);
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt32:
			return WritePrimitive<uint32_t>(data, meta, obj);
		case ObjectPrimitiveType::UInt63:
		case ObjectPrimitiveType::UInt64:
			return WritePrimitive<uint64_t>(data, meta, obj);
		case ObjectPrimitiveType::Int8:
			return WritePrimitive<int8_t>(data, meta, obj);
		case ObjectPrimitiveType::Int16:
			return WritePrimitive<int16_t>(data, meta, obj);
		case ObjectPrimitiveType::Int32:
			return WritePrimitive<int32_t>(data, meta, obj);
		case ObjectPrimitiveType::Int64:
		// Fiat Objects
		case ObjectPrimitiveType::FiatConceptClass:
			return WritePrimitive<FiatConceptClass>(data, meta, obj);
		case ObjectPrimitiveType::FiatDataClass:
			return WritePrimitive<FiatDataClass>(data, meta, obj);
		// Functions and Procedures
		case ObjectPrimitiveType::IntrinsicFunc:
			return WritePrimitive<IntrinsicFunc>(data, meta, obj);
		// Structures
		case ObjectPrimitiveType::Struct:
			return WritePrimitive<Struct>(data, meta, obj);
		// Opaques
		case ObjectPrimitiveType::Opaque:
			return WritePrimitive<OpaqueAccess>(data, meta, obj);
		case ObjectPrimitiveType::OpaqueStub:
			return WritePrimitive<OpaqueStub>(data, meta, obj);
		case ObjectPrimitiveType::OpaqueClassInfo:
			return WritePrimitive<OpaqueClassInfo>(data, meta, obj);
		case ObjectPrimitiveType::OpaqueProc:
			return WritePrimitive<OpaqueProc>(data, meta, obj);
		// Collections
		case ObjectPrimitiveType::List:
			return WritePrimitive<vector<Object>>(data, meta, obj);
		case ObjectPrimitiveType::Multiset:
			return WritePrimitive<Multiset<Object>>(data, meta, obj);
		// Reflection
		case ObjectPrimitiveType::Interface:
			return WritePrimitive<Interface>(data, meta, obj);
		case ObjectPrimitiveType::Subsymbol:
			return WritePrimitive<Subsymbol>(data, meta, obj);
		case ObjectPrimitiveType::InterfaceDefinition:
			return WritePrimitive<InterfaceDefinition>(data, meta, obj);
		case ObjectPrimitiveType::SymbolDefinition:
			return WritePrimitive<SymbolDefinition>(data, meta, obj);
		// Resources
		case ObjectPrimitiveType::Uuid:
			return WritePrimitive<uuid>(data, meta, obj);
		// Misc
		case ObjectPrimitiveType::RootObject:
			return WritePrimitive<RootObject>(data, meta, obj);
		case ObjectPrimitiveType::MapEntry:
			return WritePrimitive<MapEntry<Object, Object>>(data, meta, obj);
		// Custom
		case ObjectPrimitiveType::CustomFiatDataClass:
		case ObjectPrimitiveType::CustomOtherDataClass:
		{
			const auto dataClass = GetDataClass();
			Serializer<Object>::Write(data, meta, obj.GetMemberOverride(dataClass.GetPreferredCanonicalField()));
		}
	}

	throw logic_error("Internal Kros Error: Invalid Enum Value");
}
