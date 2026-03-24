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

#include <Kros/Core/Symbolic/Standard/Standard.hpp>

#include <boost/uuid/nil_generator.hpp>
#include <Kros/Utils/Text/utf_view.hpp>

using namespace std;
using namespace Kros;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Core::Expressions;

namespace
{
	Id MakeId(utf8_view domain, utf8_view path)
	{
		static const auto nil = boost::uuids::nil_generator()();

		return Id { nil, domain + utf8(".") + path };
	}
}

Interface Standard::interface()
{
	static Core::Interface sInterface { MakeId(u8"dev.kros", u8"Kros.Core.Standard"), 1 };

	return sInterface;
}

// Basic
Subsymbol Standard::Object::symbol()		{ return Core::Subsymbol { Standard::interface(), "object" }; }
Subsymbol Standard::Object::symbolof_is()	{ return Core::Subsymbol { Object::symbol(), "is" }; }
Subsymbol Standard::Void::symbol()			{ return Core::Subsymbol { Standard::interface(), "void" }; }
Subsymbol Standard::Bool::symbol()			{ return Core::Subsymbol { Standard::interface(), "bool" }; }
Subsymbol Standard::Integer::symbol()		{ return Core::Subsymbol { Standard::interface(), "integer" }; }

// Types
Subsymbol Standard::ClassInfo::symbol()							{ return Core::Subsymbol { Standard::interface(), "classinfo" }; }
Subsymbol Standard::ClassInfo::MemberOverrides::symbol()		{ return Core::Subsymbol { ClassInfo::symbol(), "MemberOverrides" }; }
Subsymbol Standard::ClassInfo::NonBaseFieldOverrides::symbol()	{ return Core::Subsymbol { ClassInfo::symbol(), "NonBaseFieldOverrides" }; }
Subsymbol Standard::DataClass::symbol()							{ return Core::Subsymbol { Standard::interface(), "dataclass" }; }
Subsymbol Standard::FiatConceptClass::symbol()					{ return Core::Subsymbol { Standard::interface(), "fiatconceptclass" }; }
Subsymbol Standard::FiatDataClass::symbol()						{ return Core::Subsymbol { Standard::interface(), "fiatdataclass" }; }

// Functions and Procedures
Subsymbol Standard::Lambda::symbol()				{ return Core::Subsymbol { Standard::interface(), "lambda" }; }
Subsymbol Standard::Lambda::Body::symbol()			{ return Core::Subsymbol { Lambda::symbol(), "Body" }; }
Subsymbol Standard::IntrinsicFunc::symbol()			{ return Core::Subsymbol { Standard::interface(), "intrinsicfunc" }; }
Subsymbol Standard::ReturnProc::symbol()			{ return Core::Subsymbol { Standard::interface(), "returnproc" }; }
Subsymbol Standard::ReturnProc::Result::symbol()	{ return Core::Subsymbol { ReturnProc::symbol(), "Result" }; }

// Access Levels
Subsymbol Standard::PrivateAccess::symbol()	{ return Core::Subsymbol { Standard::interface(), "privateaccess" }; }

// Structures
Subsymbol Standard::Struct::symbol()		{ return Core::Subsymbol { Standard::interface(), "struct" }; }

// Opaques
Subsymbol Standard::Opaque::symbol()										{ return Core::Subsymbol { Standard::interface(), "opaque" }; }
Subsymbol Standard::OpaqueStub::symbol()									{ return Core::Subsymbol { Standard::interface(), "opaquestub" }; }
Subsymbol Standard::OpaqueClass::symbol()									{ return Core::Subsymbol { Standard::interface(), "opaqueclass" }; }
Subsymbol Standard::OpaqueClass::Info::symbol()								{ return Core::Subsymbol { OpaqueClass::symbol(), "info" }; }
Subsymbol Standard::OpaqueClass::CreateWith::symbol()						{ return Core::Subsymbol { OpaqueClass::symbol(), "createwith" }; }
Subsymbol Standard::OpaqueClassInfo::symbol()								{ return Core::Subsymbol { Standard::interface(), "opaqueclassinfo" }; }
Subsymbol Standard::OpaqueClassInfo::DirectBases::symbol()					{ return Core::Subsymbol { OpaqueClassInfo::symbol(), "DirectBases" }; }
Subsymbol Standard::OpaqueClassInfo::DirectOpaqueBases::symbol()			{ return Core::Subsymbol { OpaqueClassInfo::symbol(), "DirectOpaqueBases" }; }
Subsymbol Standard::OpaqueClassInfo::DirectConceptBases::symbol()			{ return Core::Subsymbol { OpaqueClassInfo::symbol(), "DirectConceptBases" }; }
Subsymbol Standard::OpaqueClassInit::symbol()								{ return Core::Subsymbol { Standard::interface(), "opaqueclassinit" }; }
Subsymbol Standard::OpaqueClassInit::Initializer::symbol()					{ return Core::Subsymbol { OpaqueClassInit::symbol(), "Initializer" }; }
Subsymbol Standard::OpaqueClassInit::StandardConstructorFunction::symbol()	{ return Core::Subsymbol { OpaqueClassInit::symbol(), "StandardConstructorFunction" }; }
Subsymbol Standard::OpaqueClassInit::Destructor::symbol()					{ return Core::Subsymbol { OpaqueClassInit::symbol(), "Destructor" }; }
Subsymbol Standard::OpaqueClassCreation::symbol()							{ return Core::Subsymbol { Standard::interface(), "opaqueclasscreation" }; }
Subsymbol Standard::OpaqueClassCreation::Info::symbol()						{ return OpaqueClass::Info::symbol(); }
Subsymbol Standard::OpaqueClassCreation::ClassInitializer::symbol()			{ return Core::Subsymbol { OpaqueClassCreation::symbol(), "ClassInitializer" }; }
Subsymbol Standard::OpaqueProcFunc::symbol()							{ return Core::Subsymbol { Standard::interface(), "opaqueprocfunc" }; }
Subsymbol Standard::OpaqueProc::symbol()								{ return Core::Subsymbol { Standard::interface(), "opaqueproc" }; }
Subsymbol Standard::OpaqueProc::Function::symbol()						{ return Core::Subsymbol { OpaqueProc::symbol(), "Function" }; }
Subsymbol Standard::OpaqueProc::Argument::symbol()						{ return Core::Subsymbol { OpaqueProc::symbol(), "Argument" }; }
Subsymbol Standard::Constructor::symbol()								{ return Core::Subsymbol { Standard::interface(), "constructor" }; }
Subsymbol Standard::Constructor::ConstructedClass::symbol()				{ return Core::Subsymbol { Constructor::symbol(), "ConstructedClass" }; }
Subsymbol Standard::Constructor::Info::symbol()							{ return Core::Subsymbol { Constructor::symbol(), "Info" }; }
Subsymbol Standard::ConcreteConstructor::symbol()						{ return Core::Subsymbol { Standard::interface(), "concreteconstructor" }; }
Subsymbol Standard::ConcreteConstructor::Create::symbol()				{ return Core::Subsymbol { Constructor::symbol(), "create" }; }
Subsymbol Standard::ConstructorInfo::symbol()							{ return Core::Subsymbol { Standard::interface(), "constructorinfo" }; }
Subsymbol Standard::ConstructorInfo::IsBase::symbol()					{ return Core::Subsymbol { ConstructorInfo::symbol(), "IsBase" }; }
Subsymbol Standard::ConstructorInfo::IsConcrete::symbol()				{ return Core::Subsymbol { ConstructorInfo::symbol(), "IsConcrete" }; }
Subsymbol Standard::OpaqueConstructorFunc::symbol()						{ return Core::Subsymbol { Standard::interface(), "opaqueconstructorfunc" }; }
Subsymbol Standard::OpaqueConstructorFuncData::symbol()					{ return Core::Subsymbol { Standard::interface(), "opaqueconstructorfuncdata" }; }
Subsymbol Standard::OpaqueConstructorFuncData::Implementation::symbol()	{ return Core::Subsymbol { ConstructorInfo::symbol(), "Implementation" }; }
Subsymbol Standard::OpaqueConstructor::symbol()							{ return Core::Subsymbol { Standard::interface(), "opaqueconstructor" }; }
Subsymbol Standard::OpaqueConstructor::Function::symbol()				{ return Core::Subsymbol { OpaqueConstructor::symbol(), "Function" }; }
Subsymbol Standard::OpaqueConstructor::Argument::symbol()				{ return Core::Subsymbol { OpaqueConstructor::symbol(), "Argument" }; }

// Collections
Subsymbol Standard::List::symbol()							{ return Core::Subsymbol { Standard::interface(), "list" }; }
Subsymbol Standard::Multiset::symbol()						{ return Core::Subsymbol { Standard::interface(), "multiset" }; }

// Enums
Subsymbol Standard::EnumValue::symbol()						{ return Core::Subsymbol { Standard::interface(), "enumvalue" }; }
Subsymbol Standard::EnumValue::Symbol::symbol()				{ return Core::Subsymbol { Standard::EnumValue::symbol(), "symbol" }; }

// Reflection
Subsymbol Standard::Interface::symbol()							{ return Core::Subsymbol { Standard::interface(), "interface" }; }
Subsymbol Standard::Subsymbol::symbol()							{ return Core::Subsymbol { Standard::interface(), "subsymbol" }; }
Subsymbol Standard::InterfaceDefinition::symbol()				{ return Core::Subsymbol { Standard::interface(), "interfacedefinition" }; }
Subsymbol Standard::SymbolDefinition::symbol()					{ return Core::Subsymbol { Standard::interface(), "symboldefinition" }; }
Subsymbol Standard::Access::symbol()							{ return Core::Subsymbol { Standard::interface(), "access" }; }
Subsymbol Standard::Access::Container::symbol()					{ return Core::Subsymbol { Access::symbol(), "Container" }; }
Subsymbol Standard::Access::Field::symbol()						{ return Core::Subsymbol { Access::symbol(), "Field" }; }
Subsymbol Standard::Apply::symbol()								{ return Core::Subsymbol { Standard::interface(), "apply" }; }
Subsymbol Standard::Apply::Function::symbol()					{ return Core::Subsymbol { Apply::symbol(), "Function" }; }
Subsymbol Standard::Apply::Argument::symbol()					{ return Core::Subsymbol { Apply::symbol(), "Argument" }; }
Subsymbol Standard::Invoke::symbol()							{ return Core::Subsymbol { Standard::interface(), "invoke" }; }
Subsymbol Standard::Invoke::Procedure::symbol()					{ return Core::Subsymbol { Invoke::symbol(), "Procedure" }; }
Subsymbol Standard::Literal::symbol()							{ return Core::Subsymbol { Standard::interface(), "literal" }; }
Subsymbol Standard::Literal::Value::symbol()					{ return Core::Subsymbol { Literal::symbol(), "Value" }; }
Subsymbol Standard::Placeholder::symbol()						{ return Core::Subsymbol { Standard::interface(), "placeholder" }; }
Subsymbol Standard::Placeholder::Identifier::symbol()			{ return Core::Subsymbol { Placeholder::symbol(), "Identifier" }; }
Subsymbol Standard::ComposeLambda::symbol()						{ return Core::Subsymbol { Standard::interface(), "composelambda" }; }
Subsymbol Standard::ComposeLambda::Parameter::symbol()			{ return Core::Subsymbol { ComposeLambda::symbol(), "Parameter" }; }
Subsymbol Standard::ComposeLambda::Body::symbol()				{ return Core::Subsymbol { ComposeLambda::symbol(), "Body" }; }
Subsymbol Standard::ComposeList::symbol()						{ return Core::Subsymbol { Standard::interface(), "composelist" }; }
Subsymbol Standard::ComposeList::Items::symbol()				{ return Core::Subsymbol { ComposeList::symbol(), "Items" }; }
Subsymbol Standard::ComposeStruct::symbol()						{ return Core::Subsymbol { Standard::interface(), "composestruct" }; }
Subsymbol Standard::ComposeStruct::MemberOverrides::symbol()	{ return Core::Subsymbol { ComposeStruct::symbol(), "MemberOverrides" }; }

// Resources
Subsymbol Standard::Uri::symbol()					{ return Core::Subsymbol { Standard::interface(), "uri" }; }
Subsymbol Standard::Uri::AsciiUri::symbol()			{ return Core::Subsymbol { Uri::symbol(), "AsciiUri" }; }
Subsymbol Standard::Uuid::symbol()					{ return Core::Subsymbol { Standard::interface(), "uuid" }; }

// Text
Subsymbol Standard::Text::symbol()					{ return Core::Subsymbol { Standard::interface(), "text" }; }
Subsymbol Standard::TextCodepoint::symbol()			{ return Core::Subsymbol { Standard::interface(), "textcodepoint" }; }

// Misc
Subsymbol Standard::RootObject::symbol()		{ return Core::Subsymbol { Standard::interface(), "rootobject" }; }
Subsymbol Standard::Nullable::symbol()			{ return Core::Subsymbol { Standard::interface(), "nullable" }; }
Subsymbol Standard::MapEntry::symbol()			{ return Core::Subsymbol { Standard::interface(), "mapentry" }; }
Subsymbol Standard::MapEntry::Key::symbol()		{ return Core::Subsymbol { ComposeList::symbol(), "Key" }; }
Subsymbol Standard::MapEntry::Value::symbol()	{ return Core::Subsymbol { ComposeList::symbol(), "Value" }; }
