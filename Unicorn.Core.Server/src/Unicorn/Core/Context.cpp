#include "Context.hpp"

#include <stack>

#include "System.hpp"
#include "detail/Local/LocalRuntime.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Expressions;

namespace
{
	stack<shared_ptr<Context>> &GetContextStack()
	{
		static thread_local stack<shared_ptr<Context>> stStack({ System::GetCurrentSystemLocalRuntime() });

		return stStack;
	}
}

void CurrentContext::Enter(shared_ptr<Context> &&context)
{
	GetContextStack().push(move(context));
}

void CurrentContext::Exit()
{
	auto &stack = GetContextStack();

	if (stack.size() <= 1)
		throw logic_error("Internal Unicorn Error: Context Stack Error");

	stack.pop();
}

const std::shared_ptr<Context> &Context::GetCurrent()
{
	return GetContextStack().top();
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
