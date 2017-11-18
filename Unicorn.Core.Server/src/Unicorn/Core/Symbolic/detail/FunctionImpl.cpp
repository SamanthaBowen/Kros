#include "FunctionImpl.hpp"

#include "Unicorn/Core/System.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

SymbolicObject FunctionImpl::operator()(SymbolicObject &&argument)
{
	SymbolicObject result;

	if (mRuntime->TryLocalEvaluateImpl(Apply(Literal(Function(shared_from_this())), Literal(move(argument))), result))
		return result;
	else
		throw BadEvaluation("The Runtime could not evaluate the Apply expression.");
}
