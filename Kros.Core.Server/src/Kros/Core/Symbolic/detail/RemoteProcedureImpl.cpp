#include "RemoteProcedureImpl.hpp"

#include "Kros/Core/System.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;
using namespace Kros::Core::Symbolic::Expressions;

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
