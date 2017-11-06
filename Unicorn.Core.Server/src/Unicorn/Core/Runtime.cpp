#include "Runtime.hpp"

#include "Unicorn/Core/Symbolic/Common/Standard.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

Runtime::Runtime() :
	mDomain(nullptr)
{
}

shared_ptr<Domain> Runtime::GetDomain()
{
	return mDomain->shared_from_this();
}

void Runtime::Start()
{
	ImportInterface(Common::Standard::interface, 0);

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
	shared_lock lk { mInterfacesMutex };

	uint32_t interfaceIndex = (index >> 32);

	const auto &interface = mInterfacesIndexed[interfaceIndex];
	return interface->GetSymbol(index & 0xffffffff);
}

uint64_t Runtime::GetSymbolIndex(const Symbol &symbol)
{
	shared_lock lk { mInterfacesMutex };

	return
		(uint64_t(GetInterfaceHalfIndex(symbol.GetInterface())) << 32) |
		symbol.mHalfIndex;
}

uint32_t Runtime::GetInterfaceHalfIndex(const shared_ptr<Interface> &interface)
{
	return mInterfacesIndexed.GetIndexOf(interface);
}

uint32_t Runtime::GetSymbolHalfIndex(Symbol symbol)
{
	return symbol.mHalfIndex;
}

shared_ptr<Interface> Runtime::ImportInterface(const Utils::Id &id)
{
	auto interface = mDomain->ImportInterface(id);
	unique_lock lk { mInterfacesMutex };

	mInterfacesIndexed.Add(interface);
	return interface;
}

void Runtime::ImportInterface(const std::shared_ptr<Interface> &interface, uint32_t halfIndex)
{
	unique_lock lk { mInterfacesMutex };

	mDomain->ImportInterface(interface);
	mInterfacesIndexed.Add(interface, halfIndex);
}

shared_ptr<Interface> Runtime::ExportInterface(const Utils::Id &id)
{
	auto interface = mDomain->ExportInterface(id);
	unique_lock lk { mInterfacesMutex };

	mInterfacesIndexed.Add(interface);
	mExportedInterfaces.insert(interface);
	return interface;
}

shared_ptr<UniqueImpl> Runtime::GetUnique(uint64_t index)
{
	return mDomain->GetUnique(index);
}

uint64_t Runtime::GetUniqueIndex(const shared_ptr<UniqueImpl> &unique)
{
	return mDomain->GetUniqueIndex(unique);
}

shared_ptr<RemoteObject> Runtime::GetRemoteObject(RemoteReference ref)
{
	return mDomain->GetRemoteObject(ref);
}
