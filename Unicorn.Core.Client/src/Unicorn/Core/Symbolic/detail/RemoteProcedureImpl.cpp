#include "RemoteProcedureImpl.hpp"

#include "Unicorn/Core/Context.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Invoke.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

SymbolicObject RemoteProcedureImpl::operator()()
{
	return CurrentContext::EvaluateImpl(Invoke(Literal(Procedure(shared_from_this()))));
}
