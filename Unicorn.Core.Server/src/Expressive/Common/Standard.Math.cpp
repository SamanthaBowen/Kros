#include "detail/DefinitionMacros.hpp"
#include "Standard.Math.hpp"

using namespace std;

using namespace Unicorn::Core::Expressive;
using namespace Unicorn::Core::Expressive::Common;

const shared_ptr<Symbol> Standard::Math::symbol = Standard::symbol->CreateSubsymbol("Math");

const shared_ptr<Symbol> Standard::Math::Not::symbol = Standard::Math::symbol->CreateSubsymbol("!_");
const shared_ptr<Symbol> Standard::Math::Or::symbol = Standard::Math::symbol->CreateSubsymbol("_|_");
const shared_ptr<Symbol> Standard::Math::And::symbol = Standard::Math::symbol->CreateSubsymbol("_&_");

DEFINE_MEMBER(Standard::Math, Equals, "_=_");
DEFINE_MEMBER(Standard::Math, LessThan, "_<_");
DEFINE_MEMBER(Standard::Math, GreaterThan, "_>_");
DEFINE_MEMBER(Standard::Math, LessThanOrEquals, "_<=_");
DEFINE_MEMBER(Standard::Math, GreaterThanOrEquals, "_>=_");

const shared_ptr<Symbol> Standard::Math::Plus::symbol = Standard::Math::symbol->CreateSubsymbol("_+_");
const shared_ptr<Symbol> Standard::Math::Negate::symbol = Standard::Math::symbol->CreateSubsymbol("-_");
const shared_ptr<Symbol> Standard::Math::Minus::symbol = Standard::Math::symbol->CreateSubsymbol("_-_");
const shared_ptr<Symbol> Standard::Math::Multiply::symbol = Standard::Math::symbol->CreateSubsymbol("_*_");
const shared_ptr<Symbol> Standard::Math::Divide::symbol = Standard::Math::symbol->CreateSubsymbol("_/_");
const shared_ptr<Symbol> Standard::Math::Modulo::symbol = Standard::Math::symbol->CreateSubsymbol("_%_");
const shared_ptr<Symbol> Standard::Math::Abs::symbol = Standard::Math::symbol->CreateSubsymbol("abs");
