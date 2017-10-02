#include "Runtime.hpp"

#include "Symbolic/Common/Standard.hpp"

using namespace std;
using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

Runtime::Runtime() :
	mUnit(nullptr)
{
	LinkInterface(Common::Standard::interface, 0);
}

shared_ptr<System> Runtime::GetSystem()
{
	return mUnit ? mUnit->GetSystem() : nullptr;
}

shared_ptr<Session> Runtime::GetSession()
{
	return mUnit ? mUnit->GetSession() : nullptr;
}

shared_ptr<Domain> Runtime::GetDomain()
{
	return mUnit->shared_from_this();
}

SymbolRef Runtime::GetSymbol(uint64_t index)
{
	uint32_t interfaceIndex = (index >> 32);

	const auto &interface = mInterfaces.right.at(interfaceIndex);
	return interface->GetSymbol(index & 0xffffffff);
}

uint64_t Runtime::GetSymbolIndex(const SymbolRef &symbol)
{
	return
		(uint64_t(mInterfaces.left.at(symbol.GetInterface())) << 32) |
		symbol.mHalfIndex;
}

shared_ptr<RemoteObject> Runtime::GetRemoteObject(RemoteReference ref)
{
	return mUnit->GetRemoteObject(ref);
}

void Runtime::LinkInterface(const std::shared_ptr<Interface> &interface, uint32_t halfIndex)
{
	mInterfaces.left.insert({interface, halfIndex});
}
