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

#include "Basic.hpp"
#include "PrimitiveCollections.hpp"
#include "Structures.hpp"
#include "Opaques.hpp"
#include "Reflection.hpp"
#include "Resources.hpp"
#include "Misc.hpp"

#include "GeneratedPrimitive.hpp"

// Functions and Procedures
#include "Kros/Core/Symbolic/IntrinsicFuncs.hpp"

// Reflection
#include "Kros/Core/Symbolic/InterfaceDefinition.hpp"

// Misc
#include "Kros/Core/Symbolic/RootObject.hpp"
#include "Kros/Core/Symbolic/Void.hpp"

#include "Kros/Core/Symbolic/detail/Serializer.hpp"

using namespace std;
using namespace boost::uuids;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Utils::Text;

// Basic
bool ObjectCaster<bool>::Is(const Object& obj)			{ return GeneratedPrimitiveObjectCaster<bool, ObjectPrimitiveType::Bool>::Is(obj); }
Object ObjectCaster<bool>::ToObject(bool val)			{ return GeneratedPrimitiveObjectCaster<bool, ObjectPrimitiveType::Bool>::ToObject(val); }
bool ObjectCaster<bool>::FromObject(const Object& obj)	{ return GeneratedPrimitiveObjectCaster<bool, ObjectPrimitiveType::Bool>::FromObject(obj); }

// Fiat Objects
bool ObjectCaster<FiatConceptClass>::Is(const Object& obj)						{ return GeneratedPrimitiveObjectCaster<FiatConceptClass, ObjectPrimitiveType::FiatConceptClass>::Is(obj); }
Object ObjectCaster<FiatConceptClass>::ToObject(const FiatConceptClass& val)	{ return GeneratedPrimitiveObjectCaster<FiatConceptClass, ObjectPrimitiveType::FiatConceptClass>::ToObject(val); }
FiatConceptClass ObjectCaster<FiatConceptClass>::FromObject(const Object& obj)	{ return GeneratedPrimitiveObjectCaster<FiatConceptClass, ObjectPrimitiveType::FiatConceptClass>::FromObject(obj); }
bool ObjectCaster<FiatDataClass>::Is(const Object& obj)							{ return GeneratedPrimitiveObjectCaster<FiatDataClass, ObjectPrimitiveType::FiatDataClass>::Is(obj); }
Object ObjectCaster<FiatDataClass>::ToObject(const FiatDataClass& val)			{ return GeneratedPrimitiveObjectCaster<FiatDataClass, ObjectPrimitiveType::FiatDataClass>::ToObject(val); }
FiatDataClass ObjectCaster<FiatDataClass>::FromObject(const Object& obj)		{ return GeneratedPrimitiveObjectCaster<FiatDataClass, ObjectPrimitiveType::FiatDataClass>::FromObject(obj); }

// Functions and Procedures
bool ObjectCaster<IntrinsicFunc>::Is(const Object& obj)						{ return GeneratedPrimitiveObjectCaster<IntrinsicFunc, ObjectPrimitiveType::IntrinsicFunc>::Is(obj); }
Object ObjectCaster<IntrinsicFunc>::ToObject(const IntrinsicFunc& val)		{ return GeneratedPrimitiveObjectCaster<IntrinsicFunc, ObjectPrimitiveType::IntrinsicFunc>::ToObject(val); }
IntrinsicFunc ObjectCaster<IntrinsicFunc>::FromObject(const Object& obj)	{ return GeneratedPrimitiveObjectCaster<IntrinsicFunc, ObjectPrimitiveType::IntrinsicFunc>::FromObject(obj); }

// Structures
bool ObjectCaster<Struct>::Is(const Object& obj)			{ return GeneratedPrimitiveObjectCaster<Struct, ObjectPrimitiveType::Struct>::Is(obj); }
Object ObjectCaster<Struct>::ToObject(const Struct& val)	{ return GeneratedPrimitiveObjectCaster<Struct, ObjectPrimitiveType::Struct>::ToObject(val); }
Struct ObjectCaster<Struct>::FromObject(const Object& obj)	{ return GeneratedPrimitiveObjectCaster<Struct, ObjectPrimitiveType::Struct>::FromObject(obj); }

// Collections
bool ObjectCaster<vector<Object>>::Is(const Object& obj)																{ return GeneratedPrimitiveObjectCaster<vector<Object>, ObjectPrimitiveType::List>::Is(obj); }
Object ObjectCaster<vector<Object>>::ToObject(const vector<Object>& val)												{ return GeneratedPrimitiveObjectCaster<vector<Object>, ObjectPrimitiveType::List>::ToObject(val); }
vector<Object> ObjectCaster<vector<Object>>::FromObject(const Object& obj)												{ return GeneratedPrimitiveObjectCaster<vector<Object>, ObjectPrimitiveType::List>::FromObject(obj); }
bool ObjectCaster<unordered_multiset<Object>>::Is(const Object& obj)													{ return GeneratedPrimitiveObjectCaster<unordered_multiset<Object>, ObjectPrimitiveType::Multiset>::Is(obj); }
Object ObjectCaster<unordered_multiset<Object>>::ToObject(const unordered_multiset<Object>& val)						{ return GeneratedPrimitiveObjectCaster<unordered_multiset<Object>, ObjectPrimitiveType::Multiset>::ToObject(val); }
unordered_multiset<Object> ObjectCaster<unordered_multiset<Object>>::FromObject(const Object& obj)						{ return GeneratedPrimitiveObjectCaster<unordered_multiset<Object>, ObjectPrimitiveType::Multiset>::FromObject(obj); }

// Opaques
bool ObjectCaster<OpaqueAccess>::Is(const Object& obj)					{ return GeneratedPrimitiveObjectCaster<OpaqueAccess, ObjectPrimitiveType::Opaque>::Is(obj); }
Object ObjectCaster<OpaqueAccess>::ToObject(const OpaqueAccess& val)	{ return GeneratedPrimitiveObjectCaster<OpaqueAccess, ObjectPrimitiveType::Opaque>::ToObject(val); }
OpaqueAccess ObjectCaster<OpaqueAccess>::FromObject(const Object& obj)	{ return GeneratedPrimitiveObjectCaster<OpaqueAccess, ObjectPrimitiveType::Opaque>::FromObject(obj); }
bool ObjectCaster<OpaqueStub>::Is(const Object& obj)					{ return GeneratedPrimitiveObjectCaster<OpaqueStub, ObjectPrimitiveType::OpaqueStub>::Is(obj); }
Object ObjectCaster<OpaqueStub>::ToObject(const OpaqueStub& val)		{ return GeneratedPrimitiveObjectCaster<OpaqueStub, ObjectPrimitiveType::OpaqueStub>::ToObject(val); }
OpaqueStub ObjectCaster<OpaqueStub>::FromObject(const Object& obj)		{ return GeneratedPrimitiveObjectCaster<OpaqueStub, ObjectPrimitiveType::OpaqueStub>::FromObject(obj); }

// Reflection
bool ObjectCaster<Interface>::Is(const Object& obj)										{ return GeneratedPrimitiveObjectCaster<Interface, ObjectPrimitiveType::Interface>::Is(obj); }
Object ObjectCaster<Interface>::ToObject(const Interface& val)							{ return GeneratedPrimitiveObjectCaster<Interface, ObjectPrimitiveType::Interface>::ToObject(val); }
Interface ObjectCaster<Interface>::FromObject(const Object& obj)						{ return GeneratedPrimitiveObjectCaster<Interface, ObjectPrimitiveType::Interface>::FromObject(obj); }
bool ObjectCaster<Subsymbol>::Is(const Object& obj)										{ return GeneratedPrimitiveObjectCaster<Subsymbol, ObjectPrimitiveType::Subsymbol>::Is(obj); }
Object ObjectCaster<Subsymbol>::ToObject(const Subsymbol& val)							{ return GeneratedPrimitiveObjectCaster<Subsymbol, ObjectPrimitiveType::Subsymbol>::ToObject(val); }
Subsymbol ObjectCaster<Subsymbol>::FromObject(const Object& obj)						{ return GeneratedPrimitiveObjectCaster<Subsymbol, ObjectPrimitiveType::Subsymbol>::FromObject(obj); }
bool ObjectCaster<InterfaceDefinition>::Is(const Object& obj)							{ return GeneratedPrimitiveObjectCaster<InterfaceDefinition, ObjectPrimitiveType::InterfaceDefinition>::Is(obj); }
Object ObjectCaster<InterfaceDefinition>::ToObject(const InterfaceDefinition& val)		{ return GeneratedPrimitiveObjectCaster<InterfaceDefinition, ObjectPrimitiveType::InterfaceDefinition>::ToObject(val); }
InterfaceDefinition ObjectCaster<InterfaceDefinition>::FromObject(const Object& obj)	{ return GeneratedPrimitiveObjectCaster<InterfaceDefinition, ObjectPrimitiveType::InterfaceDefinition>::FromObject(obj); }
bool ObjectCaster<SymbolDefinition>::Is(const Object& obj)								{ return GeneratedPrimitiveObjectCaster<SymbolDefinition, ObjectPrimitiveType::SymbolDefinition>::Is(obj); }
Object ObjectCaster<SymbolDefinition>::ToObject(const SymbolDefinition& val)			{ return GeneratedPrimitiveObjectCaster<SymbolDefinition, ObjectPrimitiveType::SymbolDefinition>::ToObject(val); }
SymbolDefinition ObjectCaster<SymbolDefinition>::FromObject(const Object& obj)			{ return GeneratedPrimitiveObjectCaster<SymbolDefinition, ObjectPrimitiveType::SymbolDefinition>::FromObject(obj); }

// Resources
bool ObjectCaster<uuid>::Is(const Object& obj)											{ return GeneratedPrimitiveObjectCaster<uuid, ObjectPrimitiveType::Uuid>::Is(obj); }
Object ObjectCaster<uuid>::ToObject(const uuid& val)									{ return GeneratedPrimitiveObjectCaster<uuid, ObjectPrimitiveType::Uuid>::ToObject(val); }
uuid ObjectCaster<uuid>::FromObject(const Object& obj)									{ return GeneratedPrimitiveObjectCaster<uuid, ObjectPrimitiveType::Uuid>::FromObject(obj); }

// Text
bool ObjectCaster<utf8>::Is(const Object& obj)											{ return GeneratedPrimitiveObjectCaster<utf8, ObjectPrimitiveType::Text>::Is(obj); }
Object ObjectCaster<utf8>::ToObject(const utf8& val)									{ return GeneratedPrimitiveObjectCaster<utf8, ObjectPrimitiveType::Text>::ToObject(val); }
utf8 ObjectCaster<utf8>::FromObject(const Object& obj)									{ return GeneratedPrimitiveObjectCaster<utf8, ObjectPrimitiveType::Text>::FromObject(obj); }

// Misc
bool ObjectCaster<nullptr_t>::Is(const Object& obj)					{ return GeneratedPrimitiveObjectCaster<nullptr_t, ObjectPrimitiveType::Null>::Is(obj); }
Object ObjectCaster<nullptr_t>::ToObject(nullptr_t val)			{ return GeneratedPrimitiveObjectCaster<nullptr_t, ObjectPrimitiveType::Null>::ToObject(val); }
nullptr_t ObjectCaster<nullptr_t>::FromObject(const Object& obj)	{ return GeneratedPrimitiveObjectCaster<nullptr_t, ObjectPrimitiveType::Null>::FromObject(obj); }
bool ObjectCaster<RootObject>::Is(const Object& obj)				{ return GeneratedPrimitiveObjectCaster<RootObject, ObjectPrimitiveType::RootObject>::Is(obj); }
Object ObjectCaster<RootObject>::ToObject(RootObject val)			{ return GeneratedPrimitiveObjectCaster<RootObject, ObjectPrimitiveType::RootObject>::ToObject(val); }
RootObject ObjectCaster<RootObject>::FromObject(const Object& obj)	{ return GeneratedPrimitiveObjectCaster<RootObject, ObjectPrimitiveType::RootObject>::FromObject(obj); }
bool ObjectCaster<Void>::Is(const Object& obj)						{ return GeneratedPrimitiveObjectCaster<Void, ObjectPrimitiveType::Void>::Is(obj); }
Object ObjectCaster<Void>::ToObject(Void val)						{ return GeneratedPrimitiveObjectCaster<Void, ObjectPrimitiveType::Void>::ToObject(val); }
Void ObjectCaster<Void>::FromObject(const Object& obj)				{ return GeneratedPrimitiveObjectCaster<Void, ObjectPrimitiveType::Void>::FromObject(obj); }
bool ObjectCaster<MapEntry<Object, Object>>::Is(const Object& obj)								{ return GeneratedPrimitiveObjectCaster<MapEntry<Object, Object>, ObjectPrimitiveType::MapEntry>::Is(obj); }
Object ObjectCaster<MapEntry<Object, Object>>::ToObject(const MapEntry<Object, Object>& val)	{ return GeneratedPrimitiveObjectCaster<MapEntry<Object, Object>, ObjectPrimitiveType::MapEntry>::ToObject(val); }
MapEntry<Object, Object> ObjectCaster<MapEntry<Object, Object>>::FromObject(const Object& obj)	{ return GeneratedPrimitiveObjectCaster<MapEntry<Object, Object>, ObjectPrimitiveType::MapEntry>::FromObject(obj); }
