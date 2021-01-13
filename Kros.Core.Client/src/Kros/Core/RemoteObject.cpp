#include "RemoteObject.hpp"

#include "detail/RemoteObjectManager.hpp"

using namespace Kros::Core;
using namespace Kros::Core::detail;

RemoteObject::RemoteObject(RemoteReference reference) :
	Kros__mReference(reference)
{
}

RemoteObject::~RemoteObject()
{
	RemoteObjectManager::GetInstance().Unuse(Kros__mReference);
	// TODO: RemoteObjectManager::GetInstance().Unhost(Kros__mReference);
}
