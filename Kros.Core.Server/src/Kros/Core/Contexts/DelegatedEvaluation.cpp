#include "DelegatedEvaluation.hpp"

using namespace std;
using namespace Kros::Core;

Symbol DelegatedEvaluation::symbol()
{
	return detail::symbols::Context::symbol();
}

OpaqueClass DelegatedEvaluation::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<DelegatedEvaluation>();

	return gSymbolicType;
}

DelegatedEvaluation::DelegatedEvaluation(Expression expression) :
	Context(symbolic_type()),
	mExpression(move(expression)),
	mFinished(false),
	mResultFuture(mResultPromise.get_future())
{
}

shared_ptr<Runtime> DelegatedEvaluation::GetRuntime()
{
	return GetParent()->GetRuntime();
}

shared_ptr<AppInstance> DelegatedEvaluation::GetAppInstance()
{
	return GetParent()->GetAppInstance();
}

shared_ptr<Domain> DelegatedEvaluation::GetDomain()
{
	return GetParent()->GetDomain();
}

shared_ptr<Task> DelegatedEvaluation::GetTask()
{
	return GetParent()->GetTask();
}

Context* DelegatedEvaluation::GetContinuation()
{
	if (mFinished)
		return GetRuntime()->GetEntryContext().get();
	else
		return this;
}

shared_future<Object> DelegatedEvaluation::GetResult() const
{
	return mResultFuture;
}

void DelegatedEvaluation::SetResult(Object result)
{
	mResultPromise.set_value(move(result));
}

void DelegatedEvaluation::SetException()
{
	mResultPromise.set_exception(make_exception_ptr(logic_error("Delegated Evaluation threw an exception.")));
}
