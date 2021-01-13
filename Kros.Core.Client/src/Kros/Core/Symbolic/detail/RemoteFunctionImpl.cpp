#include "RemoteFunctionImpl.hpp"

#include "Kros/Core/Context.hpp"
#include "Kros/Core/Symbolic/Expressions/Apply.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;
using namespace Kros::Core::Symbolic::Expressions;

SymbolicObject RemoteFunctionImpl::operator()(SymbolicObject &&argument)
{
	return CurrentContext::EvaluateImpl(Apply(Literal(Function(shared_from_this())), Literal(move(argument))));
}
