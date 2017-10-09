#include "Domain.hpp"

using namespace std;
using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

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

shared_ptr<Domain> Domain::GetDomain()
{
	return shared_from_this();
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

void Domain::HandleRuntimeStopped(shared_ptr<Runtime> runtime)
{
	{
		scoped_lock lk { mRunningRuntimesMutex };
		mRunningRuntimes.erase(runtime);
	}

	if (mPrimaryRuntimes.count(runtime) > 0)
		Stop();
}

Symbol Domain::GetSymbol(uint64_t index)
{
	throw logic_error("This probably shouldn't be a virtual function of Context... just Runtime and WrapperContext.");
}

uint64_t Domain::GetSymbolIndex(const Symbol &symbol)
{
	throw logic_error("This probably shouldn't be a virtual function of Context... just Runtime and WrapperContext.");
}

shared_ptr<Interface> Domain::ImportInterface(const Utils::Id &id)
{
	throw logic_error("This probably shouldn't be a virtual function of Context... just Runtime and WrapperContext.");
}

shared_ptr<Interface> Domain::ExportInterface(const Utils::Id &id)
{
	throw logic_error("This probably shouldn't be a virtual function of Context... just Runtime and WrapperContext.");
}

shared_ptr<RemoteObject> Domain::GetRemoteObject(RemoteReference ref)
{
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

void Domain::UseRemoteObject(const shared_ptr<RemoteObject> &remoteObject)
{
	mUsingObjects.emplace(remoteObject->mRef, remoteObject);
}

void Domain::UnhostRemoteObject(RemoteReference ref)
{
	if (mHostedObjects.count(ref) > 0)
	{
		// TODO: Evaluate<void>(Free(ref));
	}
}
