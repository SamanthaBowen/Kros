#include "LocalFunctionImpl.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

SymbolicObject LocalFunctionImpl::operator()(SymbolicObject &&argument)
{
	return mFunction(move(argument));
}
