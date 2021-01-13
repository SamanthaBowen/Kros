#include "LocalFunctionImpl.hpp"

#include "Kros/Core/Context.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;
using namespace Kros::Core::Symbolic::Expressions;

SymbolicObject LocalFunctionImpl::operator()(SymbolicObject &&argument)
{
	return mFunction(move(argument));
}
