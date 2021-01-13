#include "LocalFunctionImpl.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;

SymbolicObject LocalFunctionImpl::operator()(SymbolicObject &&argument)
{
	return mFunction(move(argument));
}
