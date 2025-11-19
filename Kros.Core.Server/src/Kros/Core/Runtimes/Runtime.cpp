#include "Runtime.hpp"

#include <Kros/Core/detail/symbols.hpp>
#include <Kros/Core/Contexts/Context.hpp>

using namespace std;
using namespace Kros::Core;

Symbol Runtime::symbol()
{
	return detail::symbols::Runtime::symbol();
}

OpaqueClass Runtime::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<Runtime>();

	return gSymbolicType;
}

Runtime::Runtime() :
	Opaque(symbolic_type()),
	mAppInstance(Context::GetCurrent()->GetAppInstance())
{
	if (GetAppInstance() == nullptr)
		throw logic_error("Runtime created outside an App Instance.");
}

shared_ptr<AppInstance> Runtime::GetAppInstance()
{
	return mAppInstance;
}

shared_ptr<EntryContext> Runtime::GetEntryContext()
{
	if (!mEntryContext)
		mEntryContext = make_shared<EntryContext>(static_pointer_cast<Runtime>(shared_from_this()));

	return mEntryContext;
}

void Runtime::NameAppInstanceOpaqueProcFunc(OpaqueProcFunc opaqueProcFunc, Symbol symbol)
{
	GetAppInstance()->NameOpaqueProcFunc(move(opaqueProcFunc), move(symbol));
}
