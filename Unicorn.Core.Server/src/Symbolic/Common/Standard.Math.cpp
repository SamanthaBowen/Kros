#include "detail/DefinitionMacros.hpp"
#include "Standard.Math.hpp"

using namespace std;
using namespace Unicorn::Core::Symbolic::Common;

DEFINE_MEMBER(Standard, Math, "Math");

DEFINE_MEMBER(Standard::Math, Not, "!_");
DEFINE_MEMBER(Standard::Math, Or, "_|_");
DEFINE_MEMBER(Standard::Math, And, "_&_");

DEFINE_MEMBER(Standard::Math, Equals, "_=_");
DEFINE_MEMBER(Standard::Math, LessThan, "_<_");
DEFINE_MEMBER(Standard::Math, GreaterThan, "_>_");
DEFINE_MEMBER(Standard::Math, LessThanOrEquals, "_<=_");
DEFINE_MEMBER(Standard::Math, GreaterThanOrEquals, "_>=_");

DEFINE_MEMBER(Standard::Math, Plus, "_+_");
DEFINE_MEMBER(Standard::Math, Negate, "-_");
DEFINE_MEMBER(Standard::Math, Minus, "_-_");
DEFINE_MEMBER(Standard::Math, Multiply, "_*_");
DEFINE_MEMBER(Standard::Math, Divide, "_/_");
DEFINE_MEMBER(Standard::Math, Modulo, "_%_");
DEFINE_MEMBER(Standard::Math, Abs, "abs");
