#include "Domain.hpp"

#include "Symbolic/detail/NamespaceImpl.hpp"
#include "Unicorn/Core/Symbolic/Exceptions/InterfaceNotFound.hpp"

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

Domain::Domain(unordered_set<shared_ptr<Runtime>> &&primaryRuntimes) :
	mCurrentStatus(Status::Stopped),
	mParentActivity(nullptr),
	mPrimaryRuntimes(move(primaryRuntimes))
{
	for (auto &&primaryRuntime : mPrimaryRuntimes)
		primaryRuntime->mDomain = this;
}

shared_ptr<Activity> Domain::GetParentActivity()
{
	return static_pointer_cast<Activity>(mParentActivity->shared_from_this());
}

shared_ptr<System> Domain::GetSystem()
{
	return mParentActivity ? mParentActivity->GetSystem() : nullptr;
}

shared_ptr<Session> Domain::GetSession()
{
	return mParentActivity ? mParentActivity->GetSession() : nullptr;
}

void Domain::Start(shared_ptr<Activity> parentActivity)
{
	if (!parentActivity)
		throw logic_error("Activity, Application, or any Domain must have a parent Activity in order to start.");

	{
		scoped_lock lk { mCurrentStatusMutex };

		switch (mCurrentStatus)
		{
			case Status::Starting:
			case Status::Started:
				throw logic_error("Domain is already running.");
				break;
			case Status::Stopping:
				throw logic_error("Domain is in the middle of being stopped.");
				break;
			case Status::Stopped:
				mCurrentStatus = Status::Starting;
				break;
		}
	}

	mParentActivity = parentActivity.get();
	mUsingUniques.Add(NamespaceImpl::GetRootNamespace(), Namespace::RootNamespaceIndex);
	mPermissionsActive.emplace(&*static_cast<Domain*>(mParentActivity)->mPermissionsActive);

	for (auto &&primaryRuntime : mPrimaryRuntimes)
		AttachRuntime(primaryRuntime);

	{
		scoped_lock lk { mCurrentStatusMutex };

		if (mCurrentStatus == Status::Starting)
			mCurrentStatus = Status::Started;
	}
}

void Domain::Stop()
{
	{
		scoped_lock lk { mCurrentStatusMutex };

		if (mCurrentStatus == Status::Starting || mCurrentStatus == Status::Started)
			mCurrentStatus = Status::Stopping;
		else
			return;
	}

	mStopping();

	unordered_set<std::shared_ptr<Runtime>> runtimesToStop;

	{
		scoped_lock lkRuntimes { mRunningRuntimesMutex };

		runtimesToStop = mRunningRuntimes;
	}

	for (auto &&runtime : runtimesToStop)
		runtime->Stop();

	mPermissionsActive = nullopt;
	mParentActivity = nullptr;

	{
		scoped_lock lk { mCurrentStatusMutex };

		mCurrentStatus = Status::Stopped;
	}

	mStopped();
}

void Domain::AttachRuntime(std::shared_ptr<Runtime> runtime)
{
	scoped_lock lk { mCurrentStatusMutex, mRunningRuntimesMutex };

	if (mCurrentStatus == Status::Stopping || mCurrentStatus == Status::Stopped)
		throw logic_error("Can not attach a Runtime to a Domain that is either stopping or stopped.");

	if (mRunningRuntimes.count(runtime) <= 0)
	{
		if (runtime->mDomain && runtime->mDomain != this)
			throw logic_error("Runtime is already attached or associated with a different Domain.");

		runtime->mDomain = this;
		mRunningRuntimes.insert(runtime);
		runtime->Start();
	}
}

shared_ptr<Module> Domain::GetModule(const Id &id)
{
	if (mParentActivity)
		return mParentActivity->GetModule(id);
	else
	{
		// TODO: Throw ModuleNotFound.
		return mParentActivity->GetModule(id);
	}
}

void Domain::HandleRuntimeStopped(shared_ptr<Runtime> runtime)
{
	{
		scoped_lock lk { mRunningRuntimesMutex };
		mRunningRuntimes.erase(runtime);
	}

	if (mPrimaryRuntimes.count(runtime) > 0)
		Stop();
}

shared_ptr<Interface> Domain::ImportInterface(const Utils::Id &id)
{
	scoped_lock lock { mInterfacesMutex };

	if (mInterfacesById.count(id) <= 0)
	{
		if (mParentActivity)
		{
			auto interface = mParentActivity->ImportInterface(id);

			mInterfacesById.emplace(interface->GetId(), interface);
			return interface;
		}
		else
			throw InterfaceNotFound("No Interface with the given ID was found in the Domain chain.");
	}

	return mInterfacesById.at(id);
}

void Domain::ImportInterface(const shared_ptr<Interface> &interface)
{
	scoped_lock lock { mInterfacesMutex };

	mInterfacesById.emplace(interface->GetId(), interface);
}

shared_ptr<Interface> Domain::ExportInterface(const Utils::Id &id)
{
	scoped_lock lock { mInterfacesMutex };

	auto interface = shared_ptr<Interface>(new Interface(id, true));
	mInterfacesById.emplace(interface->GetId(), interface);
	return interface;
}

shared_ptr<Runtime> Domain::GetExportingRuntime(const shared_ptr<Interface> &interface)
{
	// TODO: Continuously updating map from Interfaces to Runtimes.
	// TODO: Override for Session so it can check Applications.

	for (auto domainItr = shared_from_this(); domainItr != nullptr; domainItr = domainItr->GetParentActivity())
	{
		scoped_lock lock { domainItr->mRunningRuntimesMutex };

		for (const auto &runtime : domainItr->mRunningRuntimes)
		{
			if (runtime->mExportedInterfaces.count(interface))
				return runtime;
		}
	}

	return nullptr;
}

std::shared_ptr<Symbolic::detail::UniqueImpl> Domain::GetUnique(uint64_t index)
{
	// TODO: shared_lock lk;

	return mUsingUniques[index];
}

uint64_t Domain::GetUniqueIndex(const std::shared_ptr<Symbolic::detail::UniqueImpl> &unique)
{
	// TODO: shared_lock lk;

	return mUsingUniques.GetIndexOf(unique);
}

shared_ptr<RemoteObject> Domain::GetRemoteObject(RemoteReference ref)
{
	// TODO: Lock?

	if (mHostedObjects.count(ref))
	{
		return mHostedObjects.at(ref).lock();
	}
	else if (mUsingObjects.count(ref))
		return mUsingObjects.at(ref);
	else
		return nullptr;
}

shared_ptr<RemoteObject> Domain::GetOrCreateRemoteObjectToUse(RemoteReference ref)
{
	// TODO: Lock?

	if (auto obj = GetRemoteObject(ref))
		return obj;
	else
	{
		// TODO: Create.

		// TODO: auto class = Evaluate(Access(Literal(ref), Common::Standard::Object::Class));
		// TODO: auto obj = CreateRemoteObjectToUse(ref, type);
		// TODO: UseRemoteObject(obj);
		throw logic_error("Creating remote objects to use is not yet supported.");
	}
}

void Domain::UnhostRemoteObject(RemoteReference ref)
{
	// TODO: Lock?

	if (mHostedObjects.count(ref) > 0)
	{
		// TODO: Evaluate<void>(Free(ref));?
	}
}

void Domain::UseRemoteObject(const shared_ptr<RemoteObject> &remoteObject)
{
	// TODO: Lock mUsingObjectsMutex?

	mUsingObjects.emplace(remoteObject->mRef, remoteObject);
}

void Domain::FreeRemoteObject(RemoteReference ref)
{
	// TODO: Lock mObjectsMutex?

	mUsingObjects.erase(ref);

	if (mHostedObjects.count(ref) > 0)
	{
		auto weakPtr = mHostedObjects.at(ref);
		mHostedObjects.erase(ref);

		if (!weakPtr.expired())
			throw logic_error("Remote Object was still in use by other Domains.");
	}
}
