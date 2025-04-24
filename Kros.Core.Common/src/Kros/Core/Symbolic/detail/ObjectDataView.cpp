#include "ObjectDataView.hpp"

#include "Kros/Core/Symbolic/Struct.hpp"

#include "Serializers/Object.hpp"
#include "Serializers/Structures.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectDataView::HasFieldOverride(Symbol field) const
{
	switch (Type.GetPrimitiveType())
	{
		// Basic
		case ObjectPrimitiveType::Void:
		case ObjectPrimitiveType::Bool:
		// Unsigned or Signed Fixed-Width Integer
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt63:
		// Unsigned Fixed-Width Integer
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt16:
		case ObjectPrimitiveType::UInt32:
		case ObjectPrimitiveType::UInt64:
		// Signed Fixed-Width Integer
		case ObjectPrimitiveType::Int8:
		case ObjectPrimitiveType::Int16:
		case ObjectPrimitiveType::Int32:
		case ObjectPrimitiveType::Int64:
		// Other Numeric Types
		case ObjectPrimitiveType::ExtendedInteger:
		// Fiat Objects
		case ObjectPrimitiveType::FiatConceptClass:
		case ObjectPrimitiveType::FiatDataClass:
		// Functions and Procedures
		case ObjectPrimitiveType::IntrinsicFunc:
		case ObjectPrimitiveType::OpaqueProc:
			return false;
		// Opaques
		case ObjectPrimitiveType::Opaque:
			// TODO: Opaque Stub field
			return false;
		case ObjectPrimitiveType::OpaqueStub:
			// TODO: Opaque Id field
			return false;
		case ObjectPrimitiveType::OpaqueClassInfo:
		// Collections
		case ObjectPrimitiveType::Multiset:
		// Reflection
		case ObjectPrimitiveType::Interface:
		case ObjectPrimitiveType::Subsymbol:
		case ObjectPrimitiveType::InterfaceDefinition:
		case ObjectPrimitiveType::SymbolDefinition:
		// Misc
		case ObjectPrimitiveType::RootObject:
		case ObjectPrimitiveType::Null:
			return false;
		// Structures
		case ObjectPrimitiveType::Struct:
		{
			auto data = array_view<uint8_t>(CanonicalEncoded.data(), CanonicalEncoded.size());
			return Serializer<Struct>::Read(data, Meta).contains(field);
		}
		// Custom
		case ObjectPrimitiveType::CustomFiatDataClass:
		case ObjectPrimitiveType::CustomOtherDataClass:
			return Type.GetDataClass().GetInfo().CanonicalFields.count(field);
	}

	throw logic_error("Internal Kros Error: Unsupported primitive type.");
}

Object ObjectDataView::GetFieldOverride(Symbol field) const
{
	switch (Type.GetPrimitiveType())
	{
		// Basic
		case ObjectPrimitiveType::Void:
		case ObjectPrimitiveType::Bool:
		// Unsigned or Signed Fixed-Width Integer
		case ObjectPrimitiveType::UInt7:
		case ObjectPrimitiveType::UInt15:
		case ObjectPrimitiveType::UInt31:
		case ObjectPrimitiveType::UInt63:
		// Unsigned Fixed-Width Integer
		case ObjectPrimitiveType::UInt8:
		case ObjectPrimitiveType::UInt16:
		case ObjectPrimitiveType::UInt32:
		case ObjectPrimitiveType::UInt64:
		// Signed Fixed-Width Integer
		case ObjectPrimitiveType::Int8:
		case ObjectPrimitiveType::Int16:
		case ObjectPrimitiveType::Int32:
		case ObjectPrimitiveType::Int64:
		// Other Numeric Types
		case ObjectPrimitiveType::ExtendedInteger:
		// Fiat Objects
		case ObjectPrimitiveType::FiatDataClass:
		// Functions and Procedures
		case ObjectPrimitiveType::IntrinsicFunc:
		case ObjectPrimitiveType::OpaqueProc:
		// Opaques
		case ObjectPrimitiveType::Opaque:
			// TODO: Opaque Stub field
		case ObjectPrimitiveType::OpaqueStub:
			// TODO: Opaque Id field
		// Reflection
		case ObjectPrimitiveType::Interface:
		case ObjectPrimitiveType::Subsymbol:
		case ObjectPrimitiveType::InterfaceDefinition:
		case ObjectPrimitiveType::SymbolDefinition:
		// Misc
		case ObjectPrimitiveType::RootObject:
		case ObjectPrimitiveType::Null:
			throw logic_error("Internal Kros Error: No field override.");
		// Structures
		case ObjectPrimitiveType::Struct:
		{
			auto data = array_view<uint8_t>(CanonicalEncoded.data(), CanonicalEncoded.size());
			return Serializer<Struct>::Read(data, Meta).at(field);
		}
		// Custom
		case ObjectPrimitiveType::CustomFiatDataClass:
		case ObjectPrimitiveType::CustomOtherDataClass:
			if (field == Type.GetDataClass().GetPreferredCanonicalField())
			{
				auto data = array_view<uint8_t>(CanonicalEncoded.data(), CanonicalEncoded.size());

				return Serializer<Object>::Read(data, Meta);
			}
			else if (Type.GetDataClass().GetInfo().CanonicalFields.count(field))
				throw logic_error("Internal Kros Error: Multiple canonical fields not yet supported.");
			else
				throw logic_error("Internal Kros Error: No field override.");
	}

	throw logic_error("Internal Kros Error: Unsupported primitive type.");
}
