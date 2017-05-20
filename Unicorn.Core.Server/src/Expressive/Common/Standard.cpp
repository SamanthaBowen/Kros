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

const shared_ptr<Symbol> Standard::Object::symbol = Standard::symbol->CreateSubsymbol("object");
const shared_ptr<Symbol> Standard::Object::Type::symbol = Standard::Object::symbol->CreateSubsymbol("type");
const shared_ptr<Symbol> Standard::Object::Is::symbol = Standard::Object::symbol->CreateSubsymbol(":_");

const shared_ptr<Symbol> Standard::Namespace::symbol = Standard::symbol->CreateSubsymbol("namespace");
const shared_ptr<Symbol> Standard::Type::symbol = Standard::symbol->CreateSubsymbol("type");
const shared_ptr<Symbol> Standard::Function::symbol = Standard::symbol->CreateSubsymbol("function");
const shared_ptr<Symbol> Standard::Procedure::symbol = Standard::symbol->CreateSubsymbol("procedure");

const shared_ptr<Symbol> Standard::Bool::symbol = Standard::symbol->CreateSubsymbol("bool");
const shared_ptr<Symbol> Standard::Number::symbol = Standard::symbol->CreateSubsymbol("number");
const shared_ptr<Symbol> Standard::Int::symbol = Standard::symbol->CreateSubsymbol("int");
// TODO: Finish

const shared_ptr<Symbol> Standard::Math::symbol = Standard::symbol->CreateSubsymbol("Math");
const shared_ptr<Symbol> Standard::Math::Not::symbol = Standard::Math::symbol->CreateSubsymbol("!_");
const shared_ptr<Symbol> Standard::Math::Or::symbol = Standard::Math::symbol->CreateSubsymbol("_|_");
const shared_ptr<Symbol> Standard::Math::And::symbol = Standard::Math::symbol->CreateSubsymbol("_&_");
const shared_ptr<Symbol> Standard::Math::Plus::symbol = Standard::Math::symbol->CreateSubsymbol("_+_");
const shared_ptr<Symbol> Standard::Math::Negate::symbol = Standard::Math::symbol->CreateSubsymbol("-_");
const shared_ptr<Symbol> Standard::Math::Minus::symbol = Standard::Math::symbol->CreateSubsymbol("_-_");
const shared_ptr<Symbol> Standard::Math::Multiply::symbol = Standard::Math::symbol->CreateSubsymbol("_*_");
const shared_ptr<Symbol> Standard::Math::Divide::symbol = Standard::Math::symbol->CreateSubsymbol("_/_");
const shared_ptr<Symbol> Standard::Math::Modulo::symbol = Standard::Math::symbol->CreateSubsymbol("_%_");
const shared_ptr<Symbol> Standard::Math::Abs::symbol = Standard::Math::symbol->CreateSubsymbol("abs");


