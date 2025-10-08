#include "EntryContext.hpp"

using namespace std;
using namespace Kros::Core;

EntryContext::EntryContext(shared_ptr<Runtime> runtime) :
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
