#include "ObjectEncodingType.hpp"

#include "Kros/Core/Symbolic/Standard/Standard.hpp"

#include "Kros/Core/Symbolic/FiatDataClass.hpp"
#include "Kros/Core/Symbolic/Lambda.hpp"
#include "Kros/Core/Symbolic/OpaqueProc.hpp"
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

#include "DataClassImpl.hpp"
#include "Serializer.hpp"
#include "SymbolicTraits.hpp"
#include "ObjectDataView.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::Expressions;
using namespace Kros::Core::detail;

ObjectEncodingType Serializer<ObjectEncodingType>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	const auto primitiveType = Serializer<ObjectPrimitiveType>::Read(data, extra);

	if (primitiveType == ObjectPrimitiveType::CustomFiatDataClass)
		return ObjectEncodingType(in_place_type<FiatDataClass>, Serializer<FiatDataClass>::Read(data, extra));
	else if (primitiveType == ObjectPrimitiveType::CustomOtherDataClass)
		return ObjectEncodingType(in_place_type<DataClass>, DataClass(Serializer<Object>::Read(data, extra)));
	else
		return primitiveType;
}

void Serializer<ObjectEncodingType>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, const ObjectEncodingType& obj)
{
	const auto primitiveType = obj.GetPrimitiveType();

	Serializer<ObjectPrimitiveType>::Write(data, extra, primitiveType);

	if (primitiveType == ObjectPrimitiveType::CustomFiatDataClass)
		Serializer<FiatDataClass>::Write(data, extra, FiatDataClass(obj.GetDataClass()));
	else if (primitiveType == ObjectPrimitiveType::CustomOtherDataClass)
		Serializer<Object>::Write(data, extra, obj.GetDataClass());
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
	else if (other == Standard::FiatDataClass::value())
		mValue = ObjectPrimitiveType::FiatDataClass;

	// Functions and Procedures
	else if (other == Standard::Lambda::value())
		mValue = ObjectPrimitiveType::Lambda;
	else if (other == Standard::OpaqueProc::value())
		mValue = ObjectPrimitiveType::OpaqueProc;

	// Structures
	else if (other == Standard::Struct::value())
		mValue = ObjectPrimitiveType::Struct;

	// Opaques
	else if (other == Standard::Opaque::value())
		mValue = ObjectPrimitiveType::Opaque;
	else if (other == Standard::OpaqueClassInfo::value())
		mValue = ObjectPrimitiveType::OpaqueClassInfo;

	// Collections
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
	else if (other == Standard::Access::value())
		mValue = ObjectPrimitiveType::Access;
	else if (other == Standard::Apply::value())
		mValue = ObjectPrimitiveType::Apply;
	else if (other == Standard::Invoke::value())
		mValue = ObjectPrimitiveType::Invoke;
	else if (other == Standard::Literal::value())
		mValue = ObjectPrimitiveType::Literal;
	else if (other == Standard::Placeholder::value())
		mValue = ObjectPrimitiveType::Placeholder;

	// Misc
	else if (other == Standard::RootObject::value())
		mValue = ObjectPrimitiveType::RootObject;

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
			case ObjectPrimitiveType::FiatDataClass:
				return Standard::FiatDataClass::value();
			// Functions and Procedures
			case ObjectPrimitiveType::Lambda:
				return Standard::Lambda::value();
			case ObjectPrimitiveType::OpaqueProc:
				return Standard::OpaqueProc::value();
			// Structures
			case ObjectPrimitiveType::Struct:
				return Standard::Struct::value();
			// Opaques
			case ObjectPrimitiveType::Opaque:
				return Standard::Opaque::value();
			case ObjectPrimitiveType::OpaqueClassInfo:
				return Standard::OpaqueClassInfo::value();
			// Multiset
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
			case ObjectPrimitiveType::Access:
				return Standard::Access::value();
			case ObjectPrimitiveType::Apply:
				return Standard::Apply::value();
			case ObjectPrimitiveType::Invoke:
				return Standard::Invoke::value();
			case ObjectPrimitiveType::Literal:
				return Standard::Literal::value();
			case ObjectPrimitiveType::Placeholder:
				return Standard::Placeholder::value();
			// Misc
			case ObjectPrimitiveType::RootObject:
				return Standard::RootObject::value();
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
	ObjectData ReadObjectDataImpl(array_view<uint8_t>& data, const ObjectDataExtra* extra)
	{
		return SymbolicTraits<T>::ToData(Serializer<T>::Read(data, extra));
	}

	template <typename T>
	void WriteImpl(vector<uint8_t>& data, ObjectDataExtra* extra, ObjectDataView obj)
	{
		array_view<uint8_t> canonicalEncoded = obj.CanonicalEncoded;

		return Serializer<T>::Write(data, extra, Serializer<T>::Read(canonicalEncoded, obj.Extra));
	}
}

ObjectData ObjectEncodingType::ReadObjectData(array_view<uint8_t>& data, const ObjectDataExtra* extra) const
{
	switch (GetPrimitiveType())
	{
		// Basic
		case ObjectPrimitiveType::Null:
			return ReadObjectDataImpl<nullptr_t>(data, extra);
		case ObjectPrimitiveType::Void:
			return ReadObjectDataImpl<Void>(data, extra);
		case ObjectPrimitiveType::Bool:
			return ReadObjectDataImpl<bool>(data, extra);
		// Integers
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
			return ReadObjectDataImpl<uint8_t>(data, extra);
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
			return ReadObjectDataImpl<uint16_t>(data, extra);
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt32:
			return ReadObjectDataImpl<uint32_t>(data, extra);
		case ObjectPrimitiveType::UInt63:
		case ObjectPrimitiveType::UInt64:
			return ReadObjectDataImpl<uint64_t>(data, extra);
		case ObjectPrimitiveType::Int8:
			return ReadObjectDataImpl<int8_t>(data, extra);
		case ObjectPrimitiveType::Int16:
			return ReadObjectDataImpl<int16_t>(data, extra);
		case ObjectPrimitiveType::Int32:
			return ReadObjectDataImpl<int32_t>(data, extra);
		case ObjectPrimitiveType::Int64:
			return ReadObjectDataImpl<int64_t>(data, extra);
		// TODO: case ObjectPrimitiveType::ExtendedInteger:
		// Fiat Objects
		case ObjectPrimitiveType::FiatDataClass:
			return ReadObjectDataImpl<FiatDataClass>(data, extra);
		// Functions and Procedures
		case ObjectPrimitiveType::Lambda:
			return ReadObjectDataImpl<Lambda>(data, extra);
		case ObjectPrimitiveType::OpaqueProc:
			return ReadObjectDataImpl<OpaqueProc>(data, extra);
		// Structures
		case ObjectPrimitiveType::Struct:
			return ReadObjectDataImpl<Struct>(data, extra);
		// Opaques
		case ObjectPrimitiveType::Opaque:
			return ReadObjectDataImpl<shared_ptr<OpaqueStub>>(data, extra);
		case ObjectPrimitiveType::OpaqueClassInfo:
			return ReadObjectDataImpl<OpaqueClassInfo>(data, extra);
		// Collections
		case ObjectPrimitiveType::Multiset:
			return ReadObjectDataImpl<Multiset<Object>>(data, extra);
		// Reflection
		case ObjectPrimitiveType::Interface:
			return ReadObjectDataImpl<Interface>(data, extra);
		case ObjectPrimitiveType::Subsymbol:
			return ReadObjectDataImpl<Subsymbol>(data, extra);
		case ObjectPrimitiveType::InterfaceDefinition:
			return ReadObjectDataImpl<InterfaceDefinition>(data, extra);
		case ObjectPrimitiveType::SymbolDefinition:
			return ReadObjectDataImpl<SymbolDefinition>(data, extra);
		case ObjectPrimitiveType::Access:
			return ReadObjectDataImpl<Access>(data, extra);
		case ObjectPrimitiveType::Apply:
			return ReadObjectDataImpl<Apply>(data, extra);
		case ObjectPrimitiveType::Invoke:
			return ReadObjectDataImpl<Invoke>(data, extra);
		case ObjectPrimitiveType::Literal:
			return ReadObjectDataImpl<Literal>(data, extra);
		case ObjectPrimitiveType::Placeholder:
			return ReadObjectDataImpl<Placeholder>(data, extra);
		// Misc
		case ObjectPrimitiveType::RootObject:
			return ReadObjectDataImpl<RootObject>(data, extra);
		// Custom
		case ObjectPrimitiveType::CustomFiatDataClass:
		case ObjectPrimitiveType::CustomOtherDataClass:
		{
			const auto dataClass = GetDataClass();
			return dataClass.mImpl->ReadObjectData(data, extra);
		}
	}

	throw logic_error("Internal Kros Error: Invalid Enum Value");
}

void ObjectEncodingType::Write(vector<uint8_t>& data, ObjectDataExtra* extra, ObjectDataView obj) const
{
	switch (GetPrimitiveType())
	{
		// Basic
		case ObjectPrimitiveType::Null:
			return WriteImpl<nullptr_t>(data, extra, obj);
		case ObjectPrimitiveType::Void:
			return WriteImpl<Void>(data, extra, obj);
		case ObjectPrimitiveType::Bool:
			return WriteImpl<bool>(data, extra, obj);
		// Integers
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
			return WriteImpl<uint8_t>(data, extra, obj);
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
			return WriteImpl<uint16_t>(data, extra, obj);
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt32:
			return WriteImpl<uint32_t>(data, extra, obj);
		case ObjectPrimitiveType::UInt63:
		case ObjectPrimitiveType::UInt64:
			return WriteImpl<uint64_t>(data, extra, obj);
		case ObjectPrimitiveType::Int8:
			return WriteImpl<int8_t>(data, extra, obj);
		case ObjectPrimitiveType::Int16:
			return WriteImpl<int16_t>(data, extra, obj);
		case ObjectPrimitiveType::Int32:
			return WriteImpl<int32_t>(data, extra, obj);
		case ObjectPrimitiveType::Int64:
		// Fiat Objects
		case ObjectPrimitiveType::FiatDataClass:
			return WriteImpl<FiatDataClass>(data, extra, obj);
		// Functions and Procedures
		case ObjectPrimitiveType::Lambda:
			return WriteImpl<Lambda>(data, extra, obj);
		case ObjectPrimitiveType::OpaqueProc:
			return WriteImpl<OpaqueProc>(data, extra, obj);
		// Structures
		case ObjectPrimitiveType::Struct:
			return WriteImpl<Struct>(data, extra, obj);
		// Opaques
		case ObjectPrimitiveType::Opaque:
			return WriteImpl<shared_ptr<OpaqueStub>>(data, extra, obj);
		case ObjectPrimitiveType::OpaqueClassInfo:
			return WriteImpl<OpaqueClassInfo>(data, extra, obj);
		// Collections
		case ObjectPrimitiveType::Multiset:
			return WriteImpl<Multiset<Object>>(data, extra, obj);
		// Reflection
		case ObjectPrimitiveType::Interface:
			return WriteImpl<Interface>(data, extra, obj);
		case ObjectPrimitiveType::Subsymbol:
			return WriteImpl<Subsymbol>(data, extra, obj);
		case ObjectPrimitiveType::InterfaceDefinition:
			return WriteImpl<InterfaceDefinition>(data, extra, obj);
		case ObjectPrimitiveType::SymbolDefinition:
			return WriteImpl<SymbolDefinition>(data, extra, obj);
		case ObjectPrimitiveType::Access:
			return WriteImpl<Access>(data, extra, obj);
		case ObjectPrimitiveType::Apply:
			return WriteImpl<Apply>(data, extra, obj);
		case ObjectPrimitiveType::Invoke:
			return WriteImpl<Invoke>(data, extra, obj);
		case ObjectPrimitiveType::Literal:
			return WriteImpl<Literal>(data, extra, obj);
		case ObjectPrimitiveType::Placeholder:
			return WriteImpl<Placeholder>(data, extra, obj);
		// Misc
		case ObjectPrimitiveType::RootObject:
			return WriteImpl<RootObject>(data, extra, obj);
		// Custom
		case ObjectPrimitiveType::CustomFiatDataClass:
		case ObjectPrimitiveType::CustomOtherDataClass:
		{
			const auto dataClass = GetDataClass();
			dataClass.mImpl->Write(data, extra, obj);
		}
	}

	throw logic_error("Internal Kros Error: Invalid Enum Value");
}
