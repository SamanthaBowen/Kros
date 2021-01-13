#include "LocalRuntime.hpp"

using namespace std;
using namespace Unicorn::Core::detail::Local;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Expressions;

bool LocalRuntime::TryLocalEvaluateImpl(const Expression &expression, SymbolicObject &result)
{
	// TODO: Use Exports.

	return false;
}

void LocalRuntime::HandleStart()
{
	throw logic_error("Internal Unicorn Error: Start should not be called on System's Chicken-and-Egg Runtime.");
}

void LocalRuntime::HandleStop()
{
}
