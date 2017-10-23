#include "Context.hpp"

#include <stack>

#include "System.hpp"
#include "detail/Local/LocalRuntime.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Expressions.hpp"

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
			//if (auto runtime = domain->GetExprotingRuntime(interface))
				//return runtime;
		}

		return nullptr;
	}
}

SymbolicObject Context::EvaluateImpl(const Expression &expression)
{
	// TODO: Implement.

	switch (expression.GetType())
	{
		case Expression::ExpressionType::Literal:
			return static_cast<const Literal &>(expression).GetValue();
		case Expression::ExpressionType::Root:
			return SymbolicNamespace(Root());
		case Expression::ExpressionType::Access:
		{
			const auto &exprAccess = static_cast<const Access &>(expression);
			auto containerObj = EvaluateImpl(*exprAccess.GetContainer());
			const auto &memberSymbol = exprAccess.GetMember();

			// If container is a struct, try Symbolic's built-in struct member access.
			SymbolicStruct containerStruct;
			if (containerObject.TryGet<SymbolicStruct>(containerStruct))
			{
				if (containerStruct.Members.count(memberSymbol))
					return containerStruct.Members.at(memberSymbol);
			}

			if (auto runtime = GetExportingRuntime(GetDomain(), memberSymbol.GetInterface()))
			{
				SymbolicObject result = monostate();

				if (runtime->TryLocalEvaluateImpl(Access(Literal(containerObj), exprAccess.GetMember()), result))
					return result;
				else
				{
					// TODO: Throw?
				}
			}
			else
				throw BadEvaluation("No Domain in Domain chain exported member symbol of Access expression.");
		}
			break;
		case Expression::ExpressionType::Apply:
		{
			const auto &exprApply = static_cast<const Apply &>(expression);
			const auto functionObj = EvaluateImpl(*exprApply.GetFunction());
			const auto argumentObject = EvaluateImpl(*exprApply.GetArgument());

			// TODO: SymbolicFunction?
			// TODO: Get function purview.
			// TODO: return runtime->Evaluate(Apply(Literal(functionObj), Literal(argumentObject)));
		}
			break;
		case Expression::ExpressionType::ExpressionOf:
			return *static_cast<const ExpressionOf &>(expression).GetExpression();
		case Expression::ExpressionType::SymbolOf:
			return static_cast<const SymbolOf &>(expression).GetSymbol();
		case Expression::ExpressionType::Placeholder:
			throw BadEvaluation("Can not evaluate Placeholders.");
		case Expression::ExpressionType::Invoke:
		{
			const auto &exprInvoke = static_cast<const Invoke &>(expression);
			const auto procedureObj = EvaluateImpl(*exprInvoke.GetProcedure());

			// TODO: SymbolicProcedure?
			// TODO: Get procedure purview.
			// TODO: return runtime->Evaluate(Invoke(Literal(procedureObj)));
		}
			break;
		case Expression::ExpressionType::Free:
			// TODO: ?
			throw logic_error("Internal Unicorn Error: Evaluation of Free not supported.");
		case Expression::ExpressionType::Return:
			// TODO: ?
			throw logic_error("Internal Unicorn Error: Evaluation of Return not supported.");
		case Expression::ExpressionType::Throw:
			// TODO: ?
			throw logic_error("Internal Unicorn Error: Evaluation of Throw not supported.");
	}

	throw BadEvaluation("Expression's type is a non-enum enum value.");
}
