#include "RemoteObject.hpp"

using namespace Unicorn::Core;

RemoteObject::RemoteObject() :
	RemoteObject(/* TODO: GetSystem() */, uint64_t(this))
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
