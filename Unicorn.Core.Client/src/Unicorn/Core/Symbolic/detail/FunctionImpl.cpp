#include "FunctionImpl.hpp"

#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Apply.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

SymbolicObject FunctionImpl::operator()(SymbolicObject &&argument)
{
	return CurrentContext::EvaluateImpl(Apply(Literal(Function(shared_from_this())), Literal(move(argument))));
}
