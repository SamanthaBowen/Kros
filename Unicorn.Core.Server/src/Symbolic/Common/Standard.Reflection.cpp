#include "Standard.Reflection.hpp"

#include "detail/DefinitionMacros.hpp"

using namespace std;

using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Common;

DEFINE_MEMBER(Standard, Reflection, "Reflection");

DEFINE_MEMBER(Standard::Reflection, Symbol, "symbol");
DEFINE_MEMBER(Standard::Reflection, Expression, "expression");
