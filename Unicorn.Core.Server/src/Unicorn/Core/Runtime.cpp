#include "Runtime.hpp"

#include "Unicorn/Core/Symbolic/Common/Standard.hpp"

using namespace std;
using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

Runtime::Runtime() :
	mDomain(nullptr)
{
	LinkInterface(Common::Standard::interface, 0);
}

shared_ptr<System> Runtime::GetSystem()
{
	return mDomain ? mDomain->GetSystem() : nullptr;
}

shared_ptr<Session> Runtime::GetSession()
{
	return mDomain ? mDomain->GetSession() : nullptr;
}

shared_ptr<Domain> Runtime::GetDomain()
{
	return mDomain->shared_from_this();
}

void Runtime::Start()
{
	// TODO: Timeout and stop offending origin's runtime.
	HandleStart();
}

void Runtime::Stop()
{
	// TODO: Timeout and stop offending origin's runtime.
	HandleStop();
	mDomain->HandleRuntimeStopped(shared_from_this());
}

Symbol Runtime::GetSymbol(uint64_t index)
{
	uint32_t interfaceIndex = (index >> 32);

	const auto &interface = mInterfaces.right.at(interfaceIndex);
	return interface->GetSymbol(index & 0xffffffff);
}

uint64_t Runtime::GetSymbolIndex(const Symbol &symbol)
{
	return
		(uint64_t(mInterfaces.left.at(symbol.GetInterface())) << 32) |
		symbol.mHalfIndex;
}

shared_ptr<Interface> Runtime::ImportInterface(const Utils::Id &id)
{
	// TODO: Implement.
}

shared_ptr<Interface> Runtime::ExportInterface(const Utils::Id &id)
{
	// TODO: Implement.
}

shared_ptr<RemoteObject> Runtime::GetRemoteObject(RemoteReference ref)
{
	return mDomain->GetRemoteObject(ref);
}

void Runtime::LinkInterface(const std::shared_ptr<Interface> &interface, uint32_t halfIndex)
{
	mInterfaces.left.insert({interface, halfIndex});
}
