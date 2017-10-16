#include "detail/Local/LocalRuntime.hpp"
#include "Context.hpp"

#include "System.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Expressions;

const std::shared_ptr<Context> &Context::GetCurrent()
{
	static thread_local std::shared_ptr<Context> stContextPtr = System::GetCurrentSystemLocalRuntime();

	return stContextPtr;
}

SymbolicObject Context::EvaluateImpl(const Expression &expression)
{
	SymbolicObject result = monostate();

	for (auto domain = GetDomain(); domain != nullptr; domain = domain->GetParentActivity())
	{
		if (domain->TryLocalEvaluateImpl(expression, result))
			return result;
	}

	throw BadEvaluation("The Context's Domain chain was unable to evaluate the given Expression.");
}
