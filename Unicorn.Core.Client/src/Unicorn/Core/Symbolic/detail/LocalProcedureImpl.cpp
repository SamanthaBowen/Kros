#include "LocalProcedureImpl.hpp"

#include "Unicorn/Core/Context.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

SymbolicObject LocalProcedureImpl::operator()()
{
	return mProcedure();
}
