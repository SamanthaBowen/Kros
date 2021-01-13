#include "LocalProcedureImpl.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;

SymbolicObject LocalProcedureImpl::operator()()
{
	return mProcedure();
}
