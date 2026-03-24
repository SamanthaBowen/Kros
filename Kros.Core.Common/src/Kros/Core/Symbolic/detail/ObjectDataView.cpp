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

#include "ObjectDataView.hpp"

#include "Kros/Core/Symbolic/Struct.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp"

#include "Serializers/Object.hpp"
#include "Serializers/Opaques.hpp"
#include "Serializers/Structures.hpp"
#include "Serializers/Types.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectDataView::HasMemberOverride(Symbol field) const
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
			return false;
		case ObjectPrimitiveType::FiatDataClass:
		{
			// TODO: Generalize Member Overrides
			auto data = array_view<uint8_t>(CanonicalEncoded.data(), CanonicalEncoded.size());
			return Serializer<FiatDataClass>::Read(data, Meta).GetInfo().MemberOverrides.contains(field);
		}
		// Functions and Procedures
		case ObjectPrimitiveType::IntrinsicFunc:
		case ObjectPrimitiveType::OpaqueProc:
			return false;
		// Opaques
		case ObjectPrimitiveType::Opaque:
		{
			// TODO: Opaque Stub field

			auto data = array_view<uint8_t>(CanonicalEncoded.data(), CanonicalEncoded.size());
			auto opaqueAccess = Serializer<OpaqueAccess>::Read(data, Meta);

			if (opaqueAccess.GetClass() == OpaqueClass::symbolic_type())
				return OpaqueClass(opaqueAccess.GetOpaque<Opaque>()).GetInfo().MemberOverrides.contains(field);
			else
				return false;
		}
		case ObjectPrimitiveType::OpaqueStub:
			// TODO: Opaque Id field
			return false;
		case ObjectPrimitiveType::OpaqueClassInfo:
		// Collections
		case ObjectPrimitiveType::List:
		case ObjectPrimitiveType::Multiset:
		// Reflection
		case ObjectPrimitiveType::Interface:
		case ObjectPrimitiveType::Subsymbol:
		case ObjectPrimitiveType::InterfaceDefinition:
		case ObjectPrimitiveType::SymbolDefinition:
		// Text
		case ObjectPrimitiveType::TextCodepoint:
		case ObjectPrimitiveType::Text:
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
			return Type.GetDataClass().GetCanonicalFields().count(field);
	}

	throw logic_error("Internal Kros Error: Unsupported primitive type.");
}

Object ObjectDataView::GetMemberOverride(Symbol field) const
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
			throw logic_error("Internal Kros Error: No field override.");
		case ObjectPrimitiveType::FiatDataClass:
		{
			auto data = array_view<uint8_t>(CanonicalEncoded.data(), CanonicalEncoded.size());
			return Serializer<FiatDataClass>::Read(data, Meta).GetInfo().MemberOverrides.at(field);
		}
		// Functions and Procedures
		case ObjectPrimitiveType::IntrinsicFunc:
		case ObjectPrimitiveType::OpaqueProc:
		// Opaques
		case ObjectPrimitiveType::Opaque:
		{
			// TODO: Opaque Stub field

			auto data = array_view<uint8_t>(CanonicalEncoded.data(), CanonicalEncoded.size());
			auto opaqueAccess = Serializer<OpaqueAccess>::Read(data, Meta);

			if (opaqueAccess.GetClass() == OpaqueClass::symbolic_type())
				return OpaqueClass(opaqueAccess.GetOpaque<Opaque>()).GetInfo().MemberOverrides.at(field);
			else
				throw logic_error("Internal Kros Error: No field override.");
		}
		case ObjectPrimitiveType::OpaqueStub:
			// TODO: Opaque Id field
		// Collections
		case ObjectPrimitiveType::List:
		case ObjectPrimitiveType::Multiset:
		// Reflection
		case ObjectPrimitiveType::Interface:
		case ObjectPrimitiveType::Subsymbol:
		case ObjectPrimitiveType::InterfaceDefinition:
		case ObjectPrimitiveType::SymbolDefinition:
		// Text
		case ObjectPrimitiveType::TextCodepoint:
		case ObjectPrimitiveType::Text:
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
			else if (Type.GetDataClass().GetCanonicalFields().count(field))
				throw logic_error("Internal Kros Error: Multiple canonical fields not yet supported.");
			else
				throw logic_error("Internal Kros Error: No member override.");
	}

	throw logic_error("Internal Kros Error: Unsupported primitive type.");
}
