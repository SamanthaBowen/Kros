#include "Runtime.hpp"

#include "Unicorn/Core/Symbolic/Common/Standard.hpp"

using namespace std;
using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;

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

	const auto &interface = mInterfaces.right.at(interfaceIndex);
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
	return mInterfaces.left.at(interface);
}

uint32_t Runtime::GetSymbolHalfIndex(Symbol symbol)
{
	return symbol.mHalfIndex;
}

shared_ptr<Interface> Runtime::ImportInterface(const Utils::Id &id)
{
	auto interface = mDomain->ImportInterface(id);
	unique_lock lk { mInterfacesMutex };

	if (mInterfaces.left.count(interface) > 0)
		return interface;
	else
	{
		for (uint32_t halfIndex = 0; halfIndex < Interface::MaxHalfIndex; ++halfIndex)
		{
			if (mInterfaces.right.count(halfIndex) <= 0)
			{
				mInterfaces.left.insert({interface, halfIndex});
				return interface;
			}
		}

		// TODO: Throw TooManyInterfaces exception.
	}
}

void Runtime::ImportInterface(const std::shared_ptr<Interface> &interface, uint32_t halfIndex)
{
	unique_lock lk { mInterfacesMutex };

	mDomain->ImportInterface(interface);
	mInterfaces.left.insert({interface, halfIndex});
}

shared_ptr<Interface> Runtime::ExportInterface(const Utils::Id &id)
{
	unique_lock lk { mInterfacesMutex };

	auto interface = mDomain->ExportInterface(id);

	if (mInterfaces.left.count(interface) > 0)
	{
		mExportedInterfaces.insert(interface);
		return interface;
	}
	else
	{
		for (uint32_t halfIndex = 0; halfIndex < Interface::MaxHalfIndex; ++halfIndex)
		{
			if (mInterfaces.right.count(halfIndex) <= 0)
			{
				auto interface = shared_ptr<Interface>(new Interface(id, true));
				mInterfaces.left.insert({interface, halfIndex});
				mExportedInterfaces.insert(interface);
				return interface;
			}
		}

		// TODO: Throw TooManyInterfaces exception.
	}
}

shared_ptr<RemoteObject> Runtime::GetRemoteObject(RemoteReference ref)
{
	return mDomain->GetRemoteObject(ref);
}
