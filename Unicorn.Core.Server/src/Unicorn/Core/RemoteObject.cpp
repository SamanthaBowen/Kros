#include <Unicorn/Core/Domain.hpp>
#include "RemoteObject.hpp"

#include "System.hpp"

using namespace Unicorn::Core;

RemoteObject::RemoteObject() :
	RemoteObject(RemoteReference(uint64_t(System::GetCurrent().get()), uint64_t(this)))
{
}

RemoteObject::RemoteObject(RemoteReference ref) :
	mRef(ref)
{
}

RemoteObject::~RemoteObject()
{
	for (auto &&host : mHosts)
		host->UnhostRemoteObject(mRef);
}
