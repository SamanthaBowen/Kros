#include "LocalProcedureImpl.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

SymbolicObject LocalProcedureImpl::operator()()
{
	return mProcedure();
}
