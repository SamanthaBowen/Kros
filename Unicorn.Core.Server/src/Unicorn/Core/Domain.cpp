#include "Domain.hpp"

using namespace std;
using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

Domain::Domain(unordered_set<shared_ptr<Runtime>> &&runtimes) :
	mParentActivity(nullptr),
	mRuntimes(move(runtimes))
{
	for (auto &&runtime : mRuntimes)
		runtime->mUnit = this;
}

void Domain::Start()
{
	// TODO: Lock, Check if Already Running

	if (!mParentActivity)
		throw logic_error("Activity, Application, or any Domain must have a parent activity.");

	mPermissionsActive.emplace(&*static_cast<Domain*>(mParentActivity)->mPermissionsActive);

	for (auto &&runtime : mRuntimes)
		runtime->Start();
}

shared_ptr<Activity> Domain::GetParentActivity()
{
	return static_pointer_cast<Activity>(mParentActivity->shared_from_this());
}

void Domain::SetParentActivity(const shared_ptr<Activity> &parentActivity)
{
	// TODO: Lock, Check if ParentActivity is running, etc.
	mParentActivity = parentActivity.get();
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

SymbolRef Domain::GetSymbol(uint64_t index)
{
	throw logic_error("This probably shouldn't be a virtual function of Context... just Runtime and WrapperContext.");
}

uint64_t Domain::GetSymbolIndex(const Symbolic::SymbolRef &symbol)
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
