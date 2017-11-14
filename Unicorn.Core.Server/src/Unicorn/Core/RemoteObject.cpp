#include <Unicorn/Core/Domain.hpp>
#include "RemoteObject.hpp"

#include "System.hpp"

using namespace Unicorn::Core;

RemoteObject::RemoteObject() :
	RemoteObject(RemoteReference(uint64_t(this)))
{
	// TODO: How are RemoteObjects constructed?
}

RemoteObject::~RemoteObject()
{
	// TODO: How are RemoteObjects destructed?

	for (auto &&host : mHosts)
	{
		// TODO: Send "Free(mRef)" to each host.
	}
}
