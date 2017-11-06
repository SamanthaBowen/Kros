#include "WrapperContext.hpp"

using namespace std;

using namespace Unicorn::Utils;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

WrapperContext::WrapperContext(const shared_ptr<Context> &innerContext) :
	mInnerContext(innerContext)
{
}

shared_ptr<Domain> WrapperContext::GetDomain()
{
	return mInnerContext->GetDomain();
}

shared_ptr<Context> WrapperContext::GetInnerContext()
{
	return mInnerContext;
}

Symbol WrapperContext::GetSymbol(uint64_t index)
{
	return mInnerContext->GetSymbol(index);
}

uint64_t WrapperContext::GetSymbolIndex(const Symbol &symbol)
{
	return mInnerContext->GetSymbolIndex(symbol);
}

shared_ptr<Interface> WrapperContext::ImportInterface(const Id &id)
{
	// TODO: Check Outer Permissions.

	return mInnerContext->ImportInterface(id);
}

shared_ptr<Interface> WrapperContext::ExportInterface(const Id &id)
{
	// TODO: Check Outer Permissions.

	return mInnerContext->ExportInterface(id);
}

shared_ptr<UniqueImpl> WrapperContext::GetUnique(uint64_t index)
{
	// TODO: Check Outer Permissions.

	return mInnerContext->GetUnique(index);
}

uint64_t WrapperContext::GetUniqueIndex(const std::shared_ptr<Symbolic::detail::UniqueImpl> &unique)
{
	// TODO: Check Outer Permissions.

	return mInnerContext->GetUniqueIndex(unique);
}

shared_ptr<RemoteObject> WrapperContext::GetRemoteObject(RemoteReference ref)
{
	// TODO: Check Outer Permissions.

	return mInnerContext->GetRemoteObject(ref);
}
