#include "RemoteObjectManager.hpp"
#include "Unicorn/Core/RemoteObject.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;

RemoteReference RemoteObjectManager::GetReference(const std::shared_ptr<RemoteObject> &obj)
{
	return obj->mRef;
}

RemoteReference RemoteObjectManager::Give(const shared_ptr<RemoteObject> &obj)
{
	// TODO: Lock

	auto ref = obj->mRef;
	mGivenObjects.emplace(ref, obj);
	return ref;
}

void RemoteObjectManager::Free(RemoteReference ref)
{
	// TODO: Lock

	mGivenObjects.erase(ref);
}

shared_ptr<RemoteObject> RemoteObjectManager::Share(RemoteReference ref)
{
	// TODO: Lock

	if (mGivenObjects.count(ref) > 0)
		return mGivenObjects.at(ref);
	else if (mHostedObjects.count(ref) > 0)
		return mHostedObjects.at(ref).lock();
	else
		throw logic_error("Object with remote reference does not exist.");
}

void RemoteObjectManager::Unhost(RemoteReference ref)
{
	// TODO: Lock

	mHostedObjects.erase(ref);
}
