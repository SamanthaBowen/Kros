#include "detail/DefinitionMacros.hpp"
#include "Standard.hpp"

using namespace std;
using namespace boost::uuids;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Expressive;
using namespace Unicorn::Core::Expressive::Common;

const shared_ptr<Interface> Standard::symbol =
	make_shared<Interface>
	(
		// Brought to you by https://www.uuidgenerator.net/.
		// a3cf831c-a069-46ca-b2ec-d25182f8ee6f
		uuid({{ 0xa3, 0xcf, 0x83, 0x1c, 0xa0, 0x69, 0x46, 0xca, 0xb2, 0xec, 0xd2, 0x51, 0x82, 0xf8, 0xee, 0x6f }}),
		"u.Standard"
	);

DEFINE_MEMBER(Standard, Object, "object");
	DEFINE_MEMBER(Standard::Object, Type, "type");
	DEFINE_MEMBER(Standard::Object, Is, ":_");
	DEFINE_MEMBER(Standard::Object, Convert, "convert");
	DEFINE_MEMBER(Standard::Object, ConvertWith, "convertwith");

DEFINE_MEMBER(Standard, Namespace, "namespace");

DEFINE_MEMBER(Standard, Type, "type");
	DEFINE_MEMBER(Standard::Type, Instance, "instance");
	DEFINE_MEMBER(Standard::Type, InstanceWith, "instancewith");
	DEFINE_MEMBER(Standard::Type, Construct, "construct");
	DEFINE_MEMBER(Standard::Type, ConstructWith, "constructwith");

DEFINE_MEMBER(Standard, Function, "function");
DEFINE_MEMBER(Standard, Procedure, "procedure");

DEFINE_MEMBER(Standard, Bool, "bool");
DEFINE_MEMBER(Standard, Number, "number");
DEFINE_MEMBER(Standard, Int, "int");
// TODO: Finish

DEFINE_MEMBER(Standard, Entry, "entry");
DEFINE_MEMBER(Standard, Unit, "unit");
