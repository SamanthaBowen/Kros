#include "EntryContext.hpp"

#include "Kros/Core/Domain.hpp"

using namespace std;
using namespace Kros::Core;

EntryContext::EntryContext(shared_ptr<Runtime> runtime) :
	// TODO: symbolic_type
	Opaque(Context::symbolic_type()),
	mRuntime(move(runtime))
{
}

shared_ptr<Runtime> EntryContext::GetRuntime()
{
	return mRuntime;
}

shared_ptr<AppInstance> EntryContext::GetAppInstance()
{
	return GetRuntime()->GetAppInstance();
}

shared_ptr<Domain> EntryContext::GetDomain()
{
	return GetAppInstance()->GetDomain();
}

shared_ptr<Task> EntryContext::GetTask()
{
	return GetDomain()->GetSystem();
}
