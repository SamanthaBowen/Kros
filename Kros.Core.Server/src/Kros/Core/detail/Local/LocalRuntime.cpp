#include "LocalRuntime.hpp"

using namespace std;
using namespace Kros::Core::detail::Local;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::Expressions;

bool LocalRuntime::TryLocalEvaluateImpl(const Expression &expression, SymbolicObject &result)
{
	// TODO: Use Exports.

	return false;
}

void LocalRuntime::HandleStart()
{
	throw logic_error("Internal Kros Error: Start should not be called on System's Chicken-and-Egg Runtime.");
}

void LocalRuntime::HandleStop()
{
}
