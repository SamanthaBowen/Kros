#include <Unicorn/Core/Unit.hpp>

using namespace std;
using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

Unit::Unit(unordered_set<shared_ptr<Runtime>> &&runtimes) :
	mRuntimes(move(runtimes))
{
	for (auto &&runtime : mRuntimes)
		runtime->mUnit = this;
}

shared_ptr<Unit> Unit::GetUnit()
{
	return shared_from_this();
}

SymbolRef Unit::GetSymbol(uint64_t index)
{
	throw logic_error("This probably shouldn't be a virtual function of Context... just Runtime and WrapperContext.");
}

uint64_t Unit::GetSymbolIndex(const Symbolic::SymbolRef &symbol)
{
	throw logic_error("This probably shouldn't be a virtual function of Context... just Runtime and WrapperContext.");
}

void Unit::Start()
{
	for (auto &&runtime : mRuntimes)
		runtime->Start();
}

shared_ptr<RemoteObject> Unit::GetRemoteObject(RemoteReference ref)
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

shared_ptr<RemoteObject> Unit::GetOrCreateRemoteObjectToUse(RemoteReference ref)
{
	if (auto obj = GetRemoteObject(ref))
		return obj;
	else
	{
		// TODO: Create.

		// TODO: auto type = Evaluate(Access(Literal(ref), Common::Standard::Object::Type));
		// TODO: auto obj = CreateRemoteObjectToUse(ref, type);
		// TODO: UseRemoteObject(obj);
		throw logic_error("Creating remote objects to use is not yet supported.");
	}
}

void Unit::UseRemoteObject(const shared_ptr<RemoteObject> &remoteObject)
{
	mUsingObjects.emplace(remoteObject->mRef, remoteObject);
}

void Unit::UnhostRemoteObject(RemoteReference ref)
{
	if (mHostedObjects.count(ref) > 0)
	{
		// TODO: Evaluate<void>(Free(ref));
	}
}
