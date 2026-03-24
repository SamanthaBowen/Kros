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

#include "Kros/Core/Symbolic/Object.hpp"

#include "detail/Serializer.hpp"
#include "detail/ObjectCaster.hpp"

#include "Class.hpp"

// Fiat Objects
#include "FiatConceptClass.hpp"
#include "FiatDataClass.hpp"

// Functions and Procedures
#include "Lambda.hpp"
#include "IntrinsicFuncs.hpp"
#include "IntrinsicProcs.hpp"

// Opaques
#include "Kros/Core/Symbolic/Opaques/OpaqueClass.hpp"
#include "Opaques/ConstructorInfo.hpp"
#include "Opaques/OpaqueClassInfo.hpp"
#include "Opaques/OpaqueClassInit.hpp"
#include "Opaques/OpaqueClassCreation.hpp"
#include "Opaques/OpaqueProc.hpp"

#include "Symbol.hpp"
#include "InterfaceDefinition.hpp"
#include "Expression.hpp"
#include "RootObject.hpp"
#include "Void.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

void Serializer<Object>::Skip(array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta)
{
	// TODO: While ObjectEncodingType shouldn't ever have any Opaques, this could be easily broken. Make this more resilient.
	const auto type = Serializer<ObjectEncodingType>::Read(data, meta);
	type.SkipObjectData(data, meta, outMeta);
}

Object Serializer<Object>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	const auto type = Serializer<ObjectEncodingType>::Read(data, meta);
	return Object(type.ReadObjectData(data, meta));
}

void Serializer<Object>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const Object& obj)
{
	Serializer<ObjectEncodingType>::Write(data, meta, obj.mData.Type);
	data.insert(data.end(), obj.mData.CanonicalEncoded.begin(), obj.mData.CanonicalEncoded.end());

	if (meta)
		meta->Add(obj.mData.Meta);
}

Object::Object(ObjectData data) :
	mData(move(data))
{
}

Object::Object(ObjectDataView data) :
	mData(data)
{
}

namespace
{
	template <typename T>
	ObjectData MakeData(DataClass dataClass, T canonicalFieldValue)
	{
		ObjectData data { move(dataClass) };
		Serializer<T>::Write(data.CanonicalEncoded, &data.Meta, move(canonicalFieldValue));

		return data;
	}

	ObjectData MakeData(DataClass dataClass, Symbol canonicalField, Object canonicalFieldValue)
	{
		const auto &canonicalFields = dataClass.GetCanonicalFields();

		if (canonicalFields.count(canonicalField))
		{
			if (canonicalFields.size() == 1)
				return MakeData(move(dataClass), move(canonicalFieldValue));
			else
				throw logic_error("Internal Kros Error: Mutliple canonical fields not yet supported.");
		}
		else
			throw invalid_argument("Not a canonical field of the data class.");
	}
}

Object::Object(DataClass dataClass, Symbol canonicalField, Object canonicalFieldValue) :
	mData(MakeData(move(dataClass), move(canonicalField), move(canonicalFieldValue)))
{
}

Object::Object() :
	Object(nullptr)
{
}

// Basic
Object::Object(Void other) :						Object(ObjectCaster<Void>::ToObject(other)) { }
Object::Object(bool other) :						Object(ObjectCaster<bool>::ToObject(other)) { }
Object::Object(int32_t other) :						Object(ObjectCaster<int32_t>::ToObject(other)) { }
Object::Object(uint32_t other) :					Object(ObjectCaster<uint32_t>::ToObject(other)) { }
Object::Object(int64_t other) :						Object(ObjectCaster<int64_t>::ToObject(other)) { }
Object::Object(uint64_t other) :					Object(ObjectCaster<uint64_t>::ToObject(other)) { }
// Structures
Object::Object(const Struct& other) :				Object(ObjectCaster<Struct>::ToObject(other)) { }
// Opaques
Object::Object(shared_ptr<Opaque> other) :			Object(OpaqueAccess(move(other))) { }
Object::Object(Opaque* other) :						Object(OpaqueAccess(move(other))) { }
// Collections
Object::Object(vector<Object> other) :				Object(ObjectCaster<vector<Object>>::ToObject(other)) { }
Object::Object(unordered_multiset<Object> other) :	Object(ObjectCaster<unordered_multiset<Object>>::ToObject(other)) { }
// Misc
Object::Object(nullptr_t other) :					Object(ObjectCaster<nullptr_t>::ToObject(other)) { }

Object::operator ObjectData() &&
{
	return std::move(mData);
}

string Object::to_literal_string() const
{
	switch (mData.Type.GetPrimitiveType())
	{
		// Basic
		case ObjectPrimitiveType::Void:
			// TODO: Void::to_string
			return "void.instance";
		case ObjectPrimitiveType::Bool:
			return to_string(object_cast<bool>(*this));
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
			return to_string(object_cast<uint8_t>(*this));
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
			return to_string(object_cast<uint16_t>(*this));
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt32:
			return to_string(object_cast<uint32_t>(*this));
		case ObjectPrimitiveType::UInt63:
		case ObjectPrimitiveType::UInt64:
			return to_string(object_cast<uint64_t>(*this));
		case ObjectPrimitiveType::Int8:
			return to_string(object_cast<int8_t>(*this));
		case ObjectPrimitiveType::Int16:
			return to_string(object_cast<int16_t>(*this));
		case ObjectPrimitiveType::Int32:
			return to_string(object_cast<int32_t>(*this));
		case ObjectPrimitiveType::Int64:
			return to_string(object_cast<int64_t>(*this));
		case ObjectPrimitiveType::ExtendedInteger:
			// TODO: implement
			return "literal(Extened Integer ...)";
		// Fiat Objects
		case ObjectPrimitiveType::FiatConceptClass:
			return object_cast<FiatConceptClass>(*this).to_string();
		case ObjectPrimitiveType::FiatDataClass:
			return object_cast<FiatDataClass>(*this).to_string();
		// Functions and Procedures
		case ObjectPrimitiveType::IntrinsicFunc:
			return object_cast<IntrinsicFunc>(*this).to_string();
		// Structs
		case ObjectPrimitiveType::Struct:
			return object_cast<Struct>(*this).to_string();
		// Opaques
		case ObjectPrimitiveType::Opaque:
			return object_cast<OpaqueAccess>(*this).to_string();
		case ObjectPrimitiveType::OpaqueStub:
			return object_cast<OpaqueStub>(*this).to_string();
		case ObjectPrimitiveType::OpaqueClassInfo:
			return object_cast<OpaqueClassInfo>(*this).to_string();
		case ObjectPrimitiveType::OpaqueProc:
			return object_cast<OpaqueProc>(*this).to_string();
		// Collections
		case ObjectPrimitiveType::List:
		{
			ostringstream str;

			str << "[";

			bool first = true;
			const auto& val = object_cast<vector<Object>>(*this);
			for (const auto &element : val)
			{
				if (first)
					first = false;
				else
					str << ",";

				str << " " << element.to_literal_string();
			}

			str << "]";
			return str.str();
		}
		case ObjectPrimitiveType::Multiset:
		{
			ostringstream str;

			str << "multiset {";

			bool first = true;
			const auto& val = object_cast<unordered_multiset<Object>>(*this);
			for (const auto &element : val)
			{
				if (first)
					first = false;
				else
					str << ",";

				str << " " << element.to_literal_string();
			}

			str << " }";
			return str.str();
		}
			// TODO: implement
			return "opaque { ... }";
		// Reflection
		case ObjectPrimitiveType::Interface:
			return object_cast<Interface>(*this).to_string();
		case ObjectPrimitiveType::Subsymbol:
			return object_cast<Subsymbol>(*this).to_string();
		case ObjectPrimitiveType::InterfaceDefinition:
			return "literal(Interface Definition ...)";
		case ObjectPrimitiveType::SymbolDefinition:
			return "literal(Symbol Definition ...)";
		// Resources
		case ObjectPrimitiveType::Uuid:
			// TODO: implement
			return "uuid { ... }";
		// Text
		case ObjectPrimitiveType::TextCodepoint:
			// TODO: implement
			return "textcodepoint { ... }";
		case ObjectPrimitiveType::Text:
			// TODO: implement
			return "text { ... }";
		// Misc
		case ObjectPrimitiveType::RootObject:
			// TODO: RootObject::to_string
			return "root";
		case ObjectPrimitiveType::Null:
			return "null";
		case ObjectPrimitiveType::MapEntry:
		{
			ostringstream str;
			const auto& val = object_cast<MapEntry<Object, Object>>(*this);

			str << "mapentry { Key = " << val.Key.to_literal_string() << ", Value = " << val.Value.to_literal_string() << " }";

			return str.str();
		}
		case ObjectPrimitiveType::CustomFiatDataClass:
			if (Object::Is<Lambda>())
			{
				const auto& lambda = object_cast<Lambda>(*this);
				return lambda.to_string();
			}
			if (Object::Is<Expression>())
			{
				const auto& expr = object_cast<Expression>(*this);
				return "expressionof(" + expr.to_string() + ")";
			}
			else
			{
				const auto& dataClass = GetDataClass();
				const auto& canonicalField = dataClass.GetPreferredCanonicalField();
				return FiatDataClass(dataClass).GetName().to_string() + "{ " + canonicalField.to_string() + "=" + GetMemberOverride(canonicalField).to_literal_string() + " }";
			}
		case ObjectPrimitiveType::CustomOtherDataClass:
			// TODO: implement
			return "literal(...)";
	}
}

DataClass Object::GetDataClass() const
{
	return mData.Type.GetDataClass();
}

bool Object::Is(const Class& type) const
{
	return visit([this] (auto x) { return Object::Is(x); }, type);
}

bool Object::Is(const DataClass& type) const
{
	return GetDataClass().SubtypeOf(type);
}

bool Object::Is(const ConceptClass& type) const
{
	return GetDataClass().SubtypeOf(type);
}

bool Object::Is(const OpaqueClass& type) const
{
	if (mData.Type.GetPrimitiveType() == ObjectPrimitiveType::Opaque)
		return object_cast<OpaqueAccess>(*this).GetClass().SubtypeOf(type);
	else
		return false;
}

Object Object::GetMemberOverride(Symbol field) const
{
	return mData.GetMemberOverride(move(field));
}
