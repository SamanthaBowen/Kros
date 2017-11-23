#include "LocalFunctionImpl.hpp"

#include "Unicorn/Core/System.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

SymbolicObject LocalFunctionImpl::operator()(SymbolicObject &&argument)
{
	return mFunction(move(argument));
}
