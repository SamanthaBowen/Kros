#include "RemoteProcedureImpl.hpp"

#include "Kros/Core/Context.hpp"
#include "Kros/Core/Symbolic/Expressions/Invoke.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;
using namespace Kros::Core::Symbolic::Expressions;

SymbolicObject RemoteProcedureImpl::operator()()
{
	return CurrentContext::EvaluateImpl(Invoke(Literal(Procedure(shared_from_this()))));
}
