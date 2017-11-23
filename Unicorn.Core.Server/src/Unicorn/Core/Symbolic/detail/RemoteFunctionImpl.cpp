#include "RemoteFunctionImpl.hpp"

#include "Unicorn/Core/System.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

inline Function FunctionImpl::AsFunction()
{
	return Function(shared_from_this());
}

SymbolicObject RemoteFunctionImpl::operator()(SymbolicObject &&argument)
{
	SymbolicObject result;

	if (mRuntime->TryLocalEvaluateImpl(Apply(Literal(AsFunction()), Literal(move(argument))), result))
		return result;
	else
		throw BadEvaluation("The Runtime could not evaluate the Apply expression.");
}
