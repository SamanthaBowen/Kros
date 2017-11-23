#include "LocalProcedureImpl.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

SymbolicObject LocalProcedureImpl::operator()()
{
	return mProcedure();
}
