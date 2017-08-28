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
	// TODO: gRemoteObjects[ref] = this;
}

RemoteObject::~RemoteObject()
{
	// TODO: gRemoteObjects.erase(ref); SendFree(ref);
}
