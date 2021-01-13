#include "LocalProcedureImpl.hpp"

#include "Kros/Core/Context.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;
using namespace Kros::Core::Symbolic::Expressions;

SymbolicObject LocalProcedureImpl::operator()()
{
	return mProcedure();
}
