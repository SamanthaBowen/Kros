#include "AppInstance.hpp"

#include <Kros/Core/detail/symbols.hpp>

#include "Kros/Core/Context.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Symbol AppInstance::symbol()
{
	return detail::symbols::AppInstance::symbol();
}

OpaqueClass AppInstance::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Create();

	return gSymbolicType;
}

shared_ptr<AppInstance> AppInstance::GetCurrent()
{
	if (const auto context = Context::GetCurrent())
		return context->GetAppInstance();
	else
		return nullptr;
}

AppInstance::AppInstance(shared_ptr<Domain> domain) :
	Opaque(symbolic_type()),
	mDomain(move(domain))
{
}

shared_ptr<Domain> AppInstance::GetDomain()
{
	return mDomain;
}

OpaqueId AppInstance::UseOpaque(shared_ptr<Opaque> opaque)
{
	const auto id = opaque->GetId();
	mOpaquesUsing.emplace(id, move(opaque));
	return id;
}

shared_ptr<Opaque> AppInstance::GetUsedOpaque(OpaqueId id)
{
	return mOpaquesUsing.at(id);
}

void AppInstance::ReleaseOpaque(OpaqueId id)
{
	mOpaquesUsing.erase(id);
}
