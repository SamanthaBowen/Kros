#include "AppInstanceInitializationContext.hpp"

#include "Kros/Core/Applications/AppInstance.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

AppInstanceInitializationContext::AppInstanceInitializationContext(shared_ptr<AppInstance> appInstance) :
	mAppInstance(move(appInstance))
{
}

shared_ptr<Runtime> AppInstanceInitializationContext::GetRuntime()
{
	return nullptr;
}

shared_ptr<AppInstance> AppInstanceInitializationContext::GetAppInstance()
{
	return mAppInstance;
}

shared_ptr<Domain> AppInstanceInitializationContext::GetDomain()
{
	return GetAppInstance()->GetDomain();
}
