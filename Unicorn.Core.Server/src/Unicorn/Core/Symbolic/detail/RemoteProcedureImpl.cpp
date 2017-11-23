#include "RemoteProcedureImpl.hpp"

#include "Unicorn/Core/System.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

inline Procedure ProcedureImpl::AsProcedure()
{
	return Procedure(shared_from_this());
}

SymbolicObject RemoteProcedureImpl::operator()()
{
	SymbolicObject result;

	if (mRuntime->TryLocalEvaluateImpl(Invoke(Literal(AsProcedure())), result))
		return result;
	else
		throw BadEvaluation("The Runtime could not evaluate the Invoke expression.");
}
