#include "Standard.Math.hpp"

using namespace std;

using namespace Unicorn::Core::Expressive;
using namespace Unicorn::Core::Expressive::Common;

const shared_ptr<Symbol> Standard::Math::symbol = Standard::symbol->CreateSubsymbol("Math");

const shared_ptr<Symbol> Standard::Math::Not::symbol = Standard::Math::symbol->CreateSubsymbol("!_");
const shared_ptr<Symbol> Standard::Math::Or::symbol = Standard::Math::symbol->CreateSubsymbol("_|_");
const shared_ptr<Symbol> Standard::Math::And::symbol = Standard::Math::symbol->CreateSubsymbol("_&_");

const shared_ptr<Symbol> Standard::Math::LessThan::symbol = Standard::Math::symbol->CreateSubsymbol("_<_");
const shared_ptr<Symbol> Standard::Math::GreaterThan::symbol = Standard::Math::symbol->CreateSubsymbol("_>_");
const shared_ptr<Symbol> Standard::Math::LessThanOrEquals::symbol = Standard::Math::symbol->CreateSubsymbol("_<=_");
const shared_ptr<Symbol> Standard::Math::GreaterThanOrEquals::symbol = Standard::Math::symbol->CreateSubsymbol("_>=_");

const shared_ptr<Symbol> Standard::Math::Plus::symbol = Standard::Math::symbol->CreateSubsymbol("_+_");
const shared_ptr<Symbol> Standard::Math::Negate::symbol = Standard::Math::symbol->CreateSubsymbol("-_");
const shared_ptr<Symbol> Standard::Math::Minus::symbol = Standard::Math::symbol->CreateSubsymbol("_-_");
const shared_ptr<Symbol> Standard::Math::Multiply::symbol = Standard::Math::symbol->CreateSubsymbol("_*_");
const shared_ptr<Symbol> Standard::Math::Divide::symbol = Standard::Math::symbol->CreateSubsymbol("_/_");
const shared_ptr<Symbol> Standard::Math::Modulo::symbol = Standard::Math::symbol->CreateSubsymbol("_%_");
const shared_ptr<Symbol> Standard::Math::Abs::symbol = Standard::Math::symbol->CreateSubsymbol("abs");
