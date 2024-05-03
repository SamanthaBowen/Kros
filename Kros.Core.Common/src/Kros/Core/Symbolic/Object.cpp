#include "Kros/Core/Symbolic/Object.hpp"

#include "detail/SymbolicTraits.hpp"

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

Object Serializer<Object>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	const auto type = Serializer<ObjectEncodingType>::Read(data, meta);
	return Object(type.ReadObjectData(data, meta));
}

void Serializer<Object>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const Object& obj)
{
	Serializer<ObjectEncodingType>::Write(data, meta, obj.mData.Type);
	obj.mData.Type.Write(data, meta, obj.mData);
}

Object::Object(ObjectData data) :
	mData(move(data))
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

// Basic
Object::Object(Void other) :						Object(SymbolicTraits<Void>::ToData(other)) { }
Object::Object(bool other) :						Object(SymbolicTraits<bool>::ToData(other)) { }
Object::Object(int32_t other) :						Object(SymbolicTraits<int32_t>::ToData(other)) { }
Object::Object(uint32_t other) :					Object(SymbolicTraits<uint32_t>::ToData(other)) { }
Object::Object(int64_t other) :						Object(SymbolicTraits<int64_t>::ToData(other)) { }
Object::Object(uint64_t other) :					Object(SymbolicTraits<uint64_t>::ToData(other)) { }
// Fiat Objects
Object::Object(FiatDataClass other) :				Object(SymbolicTraits<FiatDataClass>::ToData(other)) { }
// Functions and Procedures
Object::Object(Lambda other) :						Object(SymbolicTraits<Lambda>::ToData(other)) { }
Object::Object(IntrinsicFunc other) :				Object(SymbolicTraits<IntrinsicFunc>::ToData(other)) { }
Object::Object(ReturnProc other) :					Object(SymbolicTraits<ReturnProc>::ToData(other)) { }
// Structures
Object::Object(const Struct& other) :				Object(SymbolicTraits<Struct>::ToData(other)) { }
// Opaques
Object::Object(shared_ptr<Opaque> other) :			Object(SymbolicTraits<shared_ptr<Opaque>>::ToData(move(other))) { }
Object::Object(Opaque* other) :						Object(SymbolicTraits<Opaque*>::ToData(move(other))) { }
Object::Object(OpaqueAccess other) :				Object(SymbolicTraits<OpaqueAccess>::ToData(move(other))) { }
Object::Object(OpaqueStub other) :					Object(SymbolicTraits<OpaqueStub>::ToData(move(other))) { }
Object::Object(const OpaqueClassInfo& other) :		Object(SymbolicTraits<OpaqueClassInfo>::ToData(move(other))) { }
Object::Object(const OpaqueClassInit& other) :		Object(SymbolicTraits<OpaqueClassInit>::ToData(move(other))) { }
Object::Object(const OpaqueClassCreation& other) :	Object(SymbolicTraits<OpaqueClassCreation>::ToData(move(other))) { }
Object::Object(OpaqueProc other) :					Object(SymbolicTraits<OpaqueProc>::ToData(other)) { }
Object::Object(OpaqueConstructor other) : 			Object(SymbolicTraits<OpaqueConstructor>::ToData(other)) { }
Object::Object(ConstructorInfo other) : 			Object(SymbolicTraits<ConstructorInfo>::ToData(other)) { }
// Collections
Object::Object(vector<Object> other) :				Object(SymbolicTraits<vector<Object>>::ToData(other)) { }
Object::Object(unordered_multiset<Object> other) :	Object(SymbolicTraits<unordered_multiset<Object>>::ToData(other)) { }
// Reflection
Object::Object(Symbol other) :						Object(SymbolicTraits<Symbol>::ToData(other)) { }
Object::Object(Interface other) :					Object(SymbolicTraits<Interface>::ToData(other)) { }
Object::Object(Subsymbol other) :					Object(SymbolicTraits<Subsymbol>::ToData(other)) { }
Object::Object(InterfaceDefinition other) :			Object(SymbolicTraits<InterfaceDefinition>::ToData(other)) { }
Object::Object(SymbolDefinition other) :			Object(SymbolicTraits<SymbolDefinition>::ToData(other)) { }
Object::Object(Expression other) :					Object(SymbolicTraits<Expression>::ToData(other)) { }
Object::Object(Access other) :						Object(SymbolicTraits<Access>::ToData(other)) { }
Object::Object(Apply other) :						Object(SymbolicTraits<Apply>::ToData(other)) { }
Object::Object(Literal other) :						Object(SymbolicTraits<Literal>::ToData(other)) { }
Object::Object(Placeholder other) :					Object(SymbolicTraits<Placeholder>::ToData(other)) { }
Object::Object(ComposeLambda other) :				Object(SymbolicTraits<ComposeLambda>::ToData(other)) { }
Object::Object(ComposeList other) :					Object(SymbolicTraits<ComposeList>::ToData(other)) { }
Object::Object(ComposeStruct other) :				Object(SymbolicTraits<ComposeStruct>::ToData(other)) { }
// Misc
Object::Object(RootObject other) :					Object(SymbolicTraits<RootObject>::ToData(other)) { }
Object::Object(nullptr_t other) :					Object(SymbolicTraits<nullptr_t>::ToData(other)) { }

// Basic
Object::operator Void() const						{ return SymbolicTraits<Void>::FromData(mData); }
Object::operator bool() const						{ return SymbolicTraits<bool>::FromData(mData); }
Object::operator int8_t() const						{ return SymbolicTraits<int8_t>::FromData(mData); }
Object::operator int16_t() const					{ return SymbolicTraits<int16_t>::FromData(mData); }
Object::operator int32_t() const					{ return SymbolicTraits<int32_t>::FromData(mData); }
Object::operator int64_t() const					{ return SymbolicTraits<int64_t>::FromData(mData); }
Object::operator uint8_t() const					{ return SymbolicTraits<uint8_t>::FromData(mData); }
Object::operator uint16_t() const					{ return SymbolicTraits<uint16_t>::FromData(mData); }
Object::operator uint32_t() const					{ return SymbolicTraits<uint32_t>::FromData(mData); }
Object::operator uint64_t() const					{ return SymbolicTraits<uint64_t>::FromData(mData); }
// Fiat Objects
Object::operator FiatDataClass() const				{ return SymbolicTraits<FiatDataClass>::FromData(mData); }
// Functions and Procedures
Object::operator Lambda() const						{ return SymbolicTraits<Lambda>::FromData(mData); }
Object::operator IntrinsicFunc() const				{ return SymbolicTraits<IntrinsicFunc>::FromData(mData); }
Object::operator ReturnProc() const					{ return SymbolicTraits<ReturnProc>::FromData(mData); }
// Structures
Object::operator Struct() const						{ return SymbolicTraits<Struct>::FromData(mData); }
// Opaques
Object::operator shared_ptr<Opaque>() const			{ return SymbolicTraits<shared_ptr<Opaque>>::FromData(mData); }
Object::operator OpaqueAccess() const				{ return SymbolicTraits<OpaqueAccess>::FromData(mData); }
Object::operator OpaqueStub() const					{ return SymbolicTraits<OpaqueStub>::FromData(mData); }
Object::operator OpaqueClassInfo() const			{ return SymbolicTraits<OpaqueClassInfo>::FromData(mData); }
Object::operator OpaqueClassInit() const			{ return SymbolicTraits<OpaqueClassInit>::FromData(mData); }
Object::operator OpaqueClassCreation() const		{ return SymbolicTraits<OpaqueClassCreation>::FromData(mData); }
Object::operator OpaqueProc() const					{ return SymbolicTraits<OpaqueProc>::FromData(mData); }
Object::operator OpaqueConstructor() const			{ return SymbolicTraits<OpaqueConstructor>::FromData(mData); }
Object::operator ConstructorInfo() const			{ return SymbolicTraits<ConstructorInfo>::FromData(mData); }
// Collections
Object::operator vector<Object>() const				{ return SymbolicTraits<vector<Object>>::FromData(mData); }
Object::operator unordered_multiset<Object>() const	{ return SymbolicTraits<unordered_multiset<Object>>::FromData(mData); }
// Reflection
Object::operator Symbol() const						{ return SymbolicTraits<Symbol>::FromData(mData); }
Object::operator Interface() const					{ return SymbolicTraits<Interface>::FromData(mData); }
Object::operator Subsymbol() const					{ return SymbolicTraits<Subsymbol>::FromData(mData); }
Object::operator InterfaceDefinition() const		{ return SymbolicTraits<InterfaceDefinition>::FromData(mData); }
Object::operator SymbolDefinition() const			{ return SymbolicTraits<SymbolDefinition>::FromData(mData); }
Object::operator Expression() const					{ return SymbolicTraits<Expression>::FromData(mData); }
Object::operator Access() const						{ return SymbolicTraits<Access>::FromData(mData); }
Object::operator Apply() const						{ return SymbolicTraits<Apply>::FromData(mData); }
Object::operator Literal() const					{ return SymbolicTraits<Literal>::FromData(mData); }
Object::operator Placeholder() const				{ return SymbolicTraits<Placeholder>::FromData(mData); }
Object::operator ComposeLambda() const				{ return SymbolicTraits<ComposeLambda>::FromData(mData); }
Object::operator ComposeList() const				{ return SymbolicTraits<ComposeList>::FromData(mData); }
Object::operator ComposeStruct() const				{ return SymbolicTraits<ComposeStruct>::FromData(mData); }
// Misc
Object::operator RootObject() const					{ return SymbolicTraits<RootObject>::FromData(mData); }

string Object::to_literal_string() const
{
	switch (mData.Type.GetPrimitiveType())
	{
		// Basic
		case ObjectPrimitiveType::Void:
			// TODO: Void::to_string
			return "void.instance";
		case ObjectPrimitiveType::Bool:
			return to_string((bool)*this);
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt8:
			return to_string((uint8_t)*this);
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt16:
			return to_string((uint16_t)*this);
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt32:
			return to_string((uint32_t)*this);
		case ObjectPrimitiveType::UInt63:
		case ObjectPrimitiveType::UInt64:
			return to_string((uint64_t)*this);
		case ObjectPrimitiveType::Int8:
			return to_string((int8_t)*this);
		case ObjectPrimitiveType::Int16:
			return to_string((int16_t)*this);
		case ObjectPrimitiveType::Int32:
			return to_string((int32_t)*this);
		case ObjectPrimitiveType::Int64:
			return to_string((int64_t)*this);
		case ObjectPrimitiveType::ExtendedInteger:
			// TODO: implement
			return "literal(Extened Integer ...)";
		// Fiat Objects
		case ObjectPrimitiveType::FiatDataClass:
			return ((FiatDataClass)*this).to_string();
		// Functions and Procedures
		case ObjectPrimitiveType::Lambda:
			return ((Lambda)*this).to_string();
		case ObjectPrimitiveType::IntrinsicFunc:
			return ((IntrinsicFunc)*this).to_string();
		case ObjectPrimitiveType::ReturnProc:
			return ((ReturnProc)*this).to_string();
		// Structs
		case ObjectPrimitiveType::Struct:
			return ((Struct)*this).to_string();
		// Opaques
		case ObjectPrimitiveType::Opaque:
			return ((OpaqueAccess)*this).to_string();
		case ObjectPrimitiveType::OpaqueStub:
			return ((OpaqueStub)*this).to_string();
		case ObjectPrimitiveType::OpaqueClassInfo:
			return ((OpaqueClassInfo)*this).to_string();
		case ObjectPrimitiveType::OpaqueProc:
			return ((OpaqueProc)*this).to_string();
		case ObjectPrimitiveType::OpaqueConstructor:
			return ((OpaqueConstructor)*this).to_string();
		// Collections
		case ObjectPrimitiveType::List:
		{
			ostringstream str;

			str << "[";

			bool first = true;
			const auto& val = (vector<Object>)(*this);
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
			const auto& val = (unordered_multiset<Object>)(*this);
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
			return ((Interface)*this).to_string();
		case ObjectPrimitiveType::Subsymbol:
			return ((Subsymbol)*this).to_string();
		case ObjectPrimitiveType::InterfaceDefinition:
			return "literal(Interface Definition ...)";
		case ObjectPrimitiveType::SymbolDefinition:
			return "literal(Symbol Definition ...)";
		case ObjectPrimitiveType::Access:
			return "expressionof(" + ((Access)*this).to_string() + ")";
		case ObjectPrimitiveType::Apply:
			return "expressionof(" + ((Apply)*this).to_string() + ")";
		case ObjectPrimitiveType::Invoke:
			return "expressionof(" + ((Apply)*this).to_string() + ")";
		case ObjectPrimitiveType::Literal:
			return "expressionof(" + ((Literal)*this).to_string() + ")";
		case ObjectPrimitiveType::Placeholder:
			return "expressionof(" + ((Placeholder)*this).to_string() + ")";
		case ObjectPrimitiveType::ComposeLambda:
			return "expressionof(" + ((ComposeLambda)*this).to_string() + ")";
		case ObjectPrimitiveType::ComposeList:
			return "expressionof(" + ((ComposeList)*this).to_string() + ")";
		case ObjectPrimitiveType::ComposeStruct:
			return "expressionof(" + ((ComposeStruct)*this).to_string() + ")";
		case ObjectPrimitiveType::RootObject:
			// TODO: RootObject::to_string
			return "root";
		case ObjectPrimitiveType::Null:
			return "null";
		case ObjectPrimitiveType::CustomFiatDataClass:
		case ObjectPrimitiveType::CustomOtherDataClass:
			// TODO: implement
			return "literal(...)";
	}
}

DataClass Object::GetDataClass() const
{
	return mData.Type.GetDataClass();
}

bool Object::Is(const DataClass& type) const
{
	return GetDataClass().SubtypeOf(type);
}

bool Object::Is(const OpaqueClass& type) const
{
	if (mData.Type.GetPrimitiveType() == ObjectPrimitiveType::Opaque)
		return OpaqueAccess(*this).GetClass().SubtypeOf(type);
	else
		return false;
}

Object Object::GetOverride(Symbol field) const
{
	return mData.GetFieldOverride(move(field));
}
