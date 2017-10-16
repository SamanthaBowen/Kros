#include "RemoteCall.hpp"

using namespace std;

using namespace Unicorn::Core;

RemoteCall::RemoteCall(const shared_ptr<Context> &calledContext, const shared_ptr<Context> &callingContext) :
	WrapperContext(calledContext),
	mCallingContext(callingContext)
{
}

shared_ptr<Context> RemoteCall::GetCallingContext()
{
	return mCallingContext;
}
