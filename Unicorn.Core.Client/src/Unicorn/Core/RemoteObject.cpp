#include "RemoteObject.hpp"

#include "detail/RemoteObjectManager.hpp"

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;

RemoteObject::RemoteObject(RemoteReference reference) :
	Unicorn__mReference(reference)
{
}

RemoteObject::~RemoteObject()
{
	RemoteObjectManager::GetInstance().Unuse(Unicorn__mReference);
	// TODO: RemoteObjectManager::GetInstance().Unhost(Unicorn__mReference);
}
