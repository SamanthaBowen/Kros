#include "RemoteObjectManager.hpp"

#include "Unicorn/Core/Context.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;

RemoteObjectManager &RemoteObjectManager::GetInstance()
{
	static RemoteObjectManager sInstance;

	return sInstance;
}

RemoteReference RemoteObjectManager::GetReference(const shared_ptr<RemoteObject> &object)
{
	return object->Unicorn__mReference;
}

shared_ptr<RemoteObject> RemoteObjectManager::Use(RemoteReference reference)
{
	// TODO: Shared Lock

	if (mUsingObjects.count(reference) > 0)
	{
		if (auto object = mUsingObjects.at(reference).lock())
			return object;
	}

	{
		// TODO: Unique Lock

		/* TODO: Create wrapper.

			Class class_ = eval(tmp(reference).class);
			mUsingObjects.emplace(reference, class_(reference));
			return mUsingObjects.at(reference);
		*/

		throw logic_error("Internal Unicorn Error: Creating new wrappers not yet implemented.");
	}
}

void RemoteObjectManager::Unuse(RemoteReference reference)
{
	// TODO: eval(free(reference)!)
}

RemoteReference RemoteObjectManager::Host(const shared_ptr<RemoteObject> &object)
{
	auto reference = GetReference(object);

	/* TODO: If hosted by this, host it.
		if (obj hosted by this)
			mRemotelyUsedObjects.insert(reference, object);
	*/

	return reference;
}
