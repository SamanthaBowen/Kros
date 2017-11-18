#include "ProcedureImpl.hpp"

#include "Unicorn/Core/System.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

SymbolicObject ProcedureImpl::operator()()
{
	SymbolicObject result;

	if (mRuntime->TryLocalEvaluateImpl(Invoke(Literal(Procedure(shared_from_this()))), result))
		return result;
	else
		throw BadEvaluation("The Runtime could not evaluate the Invoke expression.");
}
