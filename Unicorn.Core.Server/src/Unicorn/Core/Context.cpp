#include "Context.hpp"

#include <stack>

#include "System.hpp"
#include "detail/Local/LocalRuntime.hpp"
#include "Symbolic/detail/NamespaceImpl.hpp"
#include "Symbolic/detail/FunctionImpl.hpp"
#include "Symbolic/detail/LocalFunctionImpl.hpp"
#include "Symbolic/detail/ProcedureImpl.hpp"
#include "Unicorn/Core/Symbolic/Function.hpp"
#include "Unicorn/Core/Symbolic/Procedure.hpp"
#include "Unicorn/Core/Symbolic/Expressions/Expressions.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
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
	switch (expression.GetType())
	{
		case Expression::ExpressionType::Literal:
			return static_cast<const Literal &>(expression).GetValue();
		case Expression::ExpressionType::Root:
			//return Namespace::GetRootNamespace();
			return Function(shared_ptr<FunctionImpl>(new LocalFunctionImpl([] (SymbolicObject &&x){ return x.Get<int>() + 1; })));
		case Expression::ExpressionType::Access:
		{
			const auto &exprAccess = static_cast<const Access &>(expression);
			auto containerObj = EvaluateImpl(*exprAccess.GetContainer());
			const auto &memberSymbol = exprAccess.GetMember();

			// If container is a struct, try Symbolic's built-in struct member access.
			SymbolicStruct containerStruct;
			if (containerObj.TryGet<SymbolicStruct>(containerStruct))
			{
				if (containerStruct.Members.count(memberSymbol))
					return containerStruct.Members.at(memberSymbol);
			}

			if (auto runtime = GetDomain()->GetExportingRuntime(memberSymbol.GetInterface()))
			{
				SymbolicObject result = monostate();

				if (runtime->TryLocalEvaluateImpl(Access(Literal(containerObj), exprAccess.GetMember()), result))
					return result;
				else
					throw BadEvaluation("The Runtime could not evaluate the Access expression.");
			}
			else
				throw BadEvaluation("No Domain in Domain chain exported member symbol of Access expression.");
		}
			break;
		case Expression::ExpressionType::Apply:
		{
			const auto &exprApply = static_cast<const Apply &>(expression);
			const auto functionObj = EvaluateImpl(*exprApply.GetFunction()).Get<Function>();

			auto argumentObject = EvaluateImpl(*exprApply.GetArgument());
			return functionObj(move(argumentObject));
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
			const auto procedureObj = EvaluateImpl(*exprInvoke.GetProcedure()).Get<Procedure>();

			return procedureObj();
		}
			break;
		case Expression::ExpressionType::Free:
			GetDomain()->mRemoteObjects.Free(static_cast<const Free &>(expression).GetRemoteReference());
			return monostate();
		case Expression::ExpressionType::Return:
			throw BadEvaluation("Direct evaluation of a Return expression is not allowed.");
		case Expression::ExpressionType::Throw:
			throw BadEvaluation("Direct evaluation of a Throw expression is not allowed.");
	}

	throw BadEvaluation("Expression's type is a non-enum enum value.");
}
