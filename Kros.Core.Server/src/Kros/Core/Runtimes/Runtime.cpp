#include "Runtime.hpp"

using namespace std;
using namespace Kros::Core;

Runtime::Runtime()
{
	if (GetAppInstance() == nullptr)
		throw logic_error("Runtime created outside an App Instance.");
}

shared_ptr<AppInstance> Runtime::GetAppInstance()
{
	return GetParent()->GetAppInstance();
}

shared_ptr<Domain> Runtime::GetDomain()
{
	return GetParent()->GetDomain();
}
