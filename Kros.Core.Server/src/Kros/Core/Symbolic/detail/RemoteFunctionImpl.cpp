#include "RemoteFunctionImpl.hpp"

#include "Kros/Core/System.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;
using namespace Kros::Core::Symbolic::Expressions;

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
