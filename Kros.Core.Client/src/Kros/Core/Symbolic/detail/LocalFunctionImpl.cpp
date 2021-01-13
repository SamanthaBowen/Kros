#include "LocalFunctionImpl.hpp"

#include "Unicorn/Core/Context.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

SymbolicObject LocalFunctionImpl::operator()(SymbolicObject &&argument)
{
	return mFunction(move(argument));
}
