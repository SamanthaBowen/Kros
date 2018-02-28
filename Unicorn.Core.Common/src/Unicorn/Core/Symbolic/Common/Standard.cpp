#include "Standard.hpp"

#include "detail/DefinitionMacros.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Common;

DEFINE_MEMBER(Standard, Accesslevel, "accesslevel");
	DEFINE_MEMBER(Standard::Accesslevel, Private, "private");
	DEFINE_MEMBER(Standard::Accesslevel, ProtectedDomain, "protected-domain");
	DEFINE_MEMBER(Standard::Accesslevel, StrictProtectedDomain, "strictprotected-domain");

DEFINE_MEMBER(Standard, Object, "object");
	DEFINE_MEMBER(Standard::Object, Class, "class");
	DEFINE_MEMBER(Standard::Object, Equals, "_=_");
	DEFINE_MEMBER(Standard::Object, Is, "_:_");
	DEFINE_MEMBER(Standard::Object, Convert, "convert");
	DEFINE_MEMBER(Standard::Object, ConvertWith, "convertwith");

DEFINE_MEMBER(Standard, Namespace, "namespace");
	DEFINE_MEMBER(Standard::Namespace, Identifier, "identifier");

DEFINE_MEMBER(Standard, Type, "type");
	DEFINE_MEMBER(Standard::Type, Instance, "instance");
	DEFINE_MEMBER(Standard::Type, InstanceWith, "instancewith");
	DEFINE_MEMBER(Standard::Type, Construct, "construct");
	DEFINE_MEMBER(Standard::Type, ConstructWith, "constructwith");

DEFINE_MEMBER(Standard, Class, "class");
	DEFINE_MEMBER(Standard::Class, Bases, "Bases");

DEFINE_MEMBER(Standard, Function, "function");
DEFINE_MEMBER(Standard, Procedure, "procedure");

DEFINE_MEMBER(Standard, Bool, "bool");
DEFINE_MEMBER(Standard, Number, "number");
DEFINE_MEMBER(Standard, Integer, "integer");
DEFINE_MEMBER(Standard, UInteger, "uinteger");
DEFINE_MEMBER(Standard, Floating, "floating");

DEFINE_MEMBER(Standard, Int, "int");
	DEFINE_MEMBER(Standard::Int, Bits, "Bits");
DEFINE_MEMBER(Standard, UInt, "uint");
	DEFINE_MEMBER(Standard::UInt, Bits, "Bits");
DEFINE_MEMBER(Standard, Float, "float");
	DEFINE_MEMBER(Standard::Float, Bits, "Bits");

DEFINE_MEMBER(Standard, Struct, "struct");
	DEFINE_MEMBER(Standard::Struct, Members, "Members");

DEFINE_MEMBER(Standard, Tuple, "tuple");
DEFINE_MEMBER(Standard, Unit, "unit");

DEFINE_MEMBER(Standard, Union, "union");

DEFINE_MEMBER(Standard, Null, "null");
DEFINE_MEMBER(Standard, Nullable, "nullable");

DEFINE_MEMBER(Standard, Entry, "entry");
	DEFINE_MEMBER(Standard::Entry, KeyElement, "KeyElement");
	DEFINE_MEMBER(Standard::Entry, ValueElement, "ValueElement");
	DEFINE_MEMBER(Standard::Entry, Key, "Key");
	DEFINE_MEMBER(Standard::Entry, Value, "Value");

DEFINE_MEMBER(Standard, Enumclass, "enumclass");
	DEFINE_MEMBER(Standard::Enumclass, Values, "values");

DEFINE_MEMBER(Standard, Event, "event");
	DEFINE_MEMBER(Standard::Event, Subscribe, "Subscribe");
	//DEFINE_MEMBER(Standard::Event, Unsubscribe, "Unsubscribe");

DEFINE_MEMBER(Standard, Subscription, "subscription");

DEFINE_MEMBER(Standard, Exception, "exception");
DEFINE_MEMBER(Standard, Throws, "throws");
