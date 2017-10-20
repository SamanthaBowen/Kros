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

namespace
{
	shared_ptr<Runtime> GetExportingRuntime(const shared_ptr<Domain> &domain, const shared_ptr<Interface> &interface)
	{
		// TODO: Continuously updating map from Interfaces to Runtimes.

		for (auto domainItr = domain; domainItr != nullptr; domainItr = domainItr->GetParentActivity())
		{
			if (auto runtime = domain->GetExprotingRuntime(interface))
				return runtime;
		}

		return nullptr;
	}
}

SymbolicObject Context::EvaluateImpl(const Expression &expression)
{
	// TODO: SymbolicObject should be able to hold SymbolicNamespaces (not just SymbolicTypes).

	switch (expression.GetType())
	{
		case Literal:
			return static_cast<const Literal &>(expression).GetValue();
		case Root:
			throw logic_error("Internal Unicorn Error: SymbolicObject does not support namespaces.");
		case Access:
		{
			const auto &exprAccess = static_cast<const Access &>(expression);
			auto containerObj = EvaluateImpl(exprAccess.GetContainer());
			const auto &memberSymbol = exprAccess.GetMember();

			// TODO: Try System.

			if (auto runtime = GetExportingRuntime(GetDomain(), memberSymbol))
				return runtime->Evaluate(Access(Literal(containerObj), exprAccess.GetMember()));
			else
				throw BadEvaluation("No Domain in Domain chain exported member symbol of Access expression.");
		}
			break;
		case Apply:
		{
			const auto &exprApply = static_cast<const Apply &>(expression);
			const auto functionObj = EvaluateImpl(exprApply.GetFunction());
			const auto argumentObject = EvlauateImpl(exprApply.GetArgument());

			// TODO: Get function purview.
			// TODO: return runtime->Evaluate(Apply(Literal(functionObj), Literal(argumentObject)));
		}
			break;
		case ExpressionOf:
			return static_cast<const ExpressionOf &>(expression).GetExpression();
		case SymbolOf:
			return static_cast<const SymbolOf &>(expression).GetSymbol();
		case Placeholder:
			throw BadEvaluation("Can not evaluate Placeholders.");
		case Invoke:
		{
			const auto &exprInvoke = static_cast<const Invoke &>(expression);
			const auto procedureObj = EvaluateImpl(exprInvoke.GetProcedure());

			// TODO: Get procedure purview.
			// TODO: return runtime->Evaluate(Invoke(Literal(procedureObj)));
		}
			break;
		case Free:
			// TODO: ?
			throw logic_error("Internal Unicorn Error: Evaluation of Free not supported.");
		case Return:
			// TODO: ?
			throw logic_error("Internal Unicorn Error: Evaluation of Return not supported.");
		case Throw:
			// TODO: ?
			throw logic_error("Internal Unicorn Error: Evaluation of Throw not supported.");
	}

	throw BadEvaluation("Expression's type is a non-enum enum value.");
}
