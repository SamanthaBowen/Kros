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
	static Core::Interface sInterface { MakeId("dev.kros", "Kros.Core.Standard"), 1 };

	return sInterface;
}

// Basic
Subsymbol Standard::Object::symbol()		{ return Core::Subsymbol { Standard::interface(), "object" }; }
Subsymbol Standard::Object::symbolof_is()	{ return Core::Subsymbol { Object::symbol(), "is" }; }
Subsymbol Standard::Void::symbol()			{ return Core::Subsymbol { Standard::interface(), "void" }; }
Subsymbol Standard::Bool::symbol()			{ return Core::Subsymbol { Standard::interface(), "bool" }; }
Subsymbol Standard::Integer::symbol()		{ return Core::Subsymbol { Standard::interface(), "integer" }; }

// Types
Subsymbol Standard::DataClass::symbol()		{ return Core::Subsymbol { Standard::interface(), "dataclass" }; }
Subsymbol Standard::FiatDataClass::symbol()	{ return Core::Subsymbol { Standard::interface(), "fiatdataclass" }; }

// Functions and Procedures
Subsymbol Standard::Lambda::symbol()		{ return Core::Subsymbol { Standard::interface(), "lambda" }; }
Subsymbol Standard::OpaqueProc::symbol()	{ return Core::Subsymbol { Standard::interface(), "opaqueproc" }; }

// Structures
Subsymbol Standard::Struct::symbol()		{ return Core::Subsymbol { Standard::interface(), "struct" }; }

// Opaques
Subsymbol Standard::Opaque::symbol()						{ return Core::Subsymbol { Standard::interface(), "opaque" }; }
Subsymbol Standard::OpaqueStub::symbol()					{ return Core::Subsymbol { Standard::interface(), "opaquestub" }; }
Subsymbol Standard::OpaqueClass::symbol()					{ return Core::Subsymbol { Standard::interface(), "opaqueclass" }; }
Subsymbol Standard::OpaqueClass::Info::symbol()				{ return Core::Subsymbol { OpaqueClass::symbol(), "info" }; }
Subsymbol Standard::OpaqueClassInfo::symbol()				{ return Core::Subsymbol { Standard::interface(), "opaqueclassinfo" }; }
Subsymbol Standard::OpaqueClassInfo::AsStruct::symbol()		{ return Core::Subsymbol { OpaqueClassInfo::symbol(), "AsStruct" }; }
Subsymbol Standard::OpaqueClassInfo::DirectBases::symbol()	{ return Core::Subsymbol { OpaqueClassInfo::symbol(), "DirectBases" }; }
Subsymbol Standard::OpaqueProcFunc::symbol()				{ return Core::Subsymbol { Standard::interface(), "opaqueprocfunc" }; }

// Collections
Subsymbol Standard::Multiset::symbol()						{ return Core::Subsymbol { Standard::interface(), "multiset" }; }

// Reflection
Subsymbol Standard::Interface::symbol()				{ return Core::Subsymbol { Standard::interface(), "interface" }; }
Subsymbol Standard::Subsymbol::symbol()				{ return Core::Subsymbol { Standard::interface(), "subsymbol" }; }
Subsymbol Standard::InterfaceDefinition::symbol()	{ return Core::Subsymbol { Standard::interface(), "interfacedefinition" }; }
Subsymbol Standard::SymbolDefinition::symbol()		{ return Core::Subsymbol { Standard::interface(), "symboldefinition" }; }
Subsymbol Standard::Access::symbol()				{ return Core::Subsymbol { Standard::interface(), "access" }; }
Subsymbol Standard::Apply::symbol()					{ return Core::Subsymbol { Standard::interface(), "apply" }; }
Subsymbol Standard::Invoke::symbol()				{ return Core::Subsymbol { Standard::interface(), "invoke" }; }
Subsymbol Standard::Literal::symbol()				{ return Core::Subsymbol { Standard::interface(), "literal" }; }
Subsymbol Standard::Placeholder::symbol()			{ return Core::Subsymbol { Standard::interface(), "placeholder" }; }

// Misc
Subsymbol Standard::RootObject::symbol()	{ return Core::Subsymbol { Standard::interface(), "rootobject" }; }
Subsymbol Standard::Nullable::symbol()		{ return Core::Subsymbol { Standard::interface(), "nullable" }; }
