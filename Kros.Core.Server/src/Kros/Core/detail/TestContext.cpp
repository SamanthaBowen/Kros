#include "TestContext.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

TestContext::TestContext(shared_ptr<AppInstance> appInstance) :
	mAppInstance(move(appInstance))
{
}

TestContext::~TestContext()
{
}

shared_ptr<AppInstance> TestContext::GetAppInstance()
{
	return mAppInstance;
}

shared_ptr<Domain> TestContext::GetDomain()
{
	return GetAppInstance()->GetDomain();
}
