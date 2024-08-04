#include "AppInstance.hpp"

#include <Kros/Core/detail/symbols.hpp>

#include "Kros/Core/detail/ContextScope.hpp"
#include "Kros/Core/Contexts/Context.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp"

#include "Application.hpp"
#include "detail/AppInstanceInitializationContext.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Symbol AppInstance::symbol()
{
	return detail::symbols::AppInstance::symbol();
}

OpaqueClass AppInstance::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<AppInstance>();

	return gSymbolicType;
}

shared_ptr<AppInstance> AppInstance::GetCurrent()
{
	if (const auto context = Context::GetCurrent())
		return context->GetAppInstance();
	else
		return nullptr;
}

AppInstance::AppInstance(shared_ptr<Domain> domain, shared_ptr<Application> application) :
	Opaque(symbolic_type()),
	mDomain(move(domain)),
	mApplication(move(application))
{
}

void AppInstance::Initialize()
{
	ContextScope ctx { make_shared<AppInstanceInitializationContext>(static_pointer_cast<AppInstance>(shared_from_this())) };

	mInitialRuntime = mDomain->CreateRuntime(mApplication->GetInitialRuntimeSetup());
}

shared_ptr<Domain> AppInstance::GetDomain() const
{
	return mDomain;
}

shared_ptr<Application> AppInstance::GetApplication() const
{
	return mApplication;
}

shared_ptr<Runtime> AppInstance::GetInitialRuntime() const
{
	return mInitialRuntime;
}

OpaqueId AppInstance::UseOpaqueStub(OpaqueStub opaqueStub)
{
	const auto id = opaqueStub.GetId();
	mOpaqueStubsUsing.emplace(id, move(opaqueStub));
	return id;
}

OpaqueId AppInstance::UseOpaque(OpaqueAccess opaqueAccess)
{
	const auto id = UseOpaqueStub(opaqueAccess.GetStub());
	mOpaqueAccessesUsing.emplace(id, move(opaqueAccess));
	return id;
}

bool AppInstance::GetHasUsedOpaqueStub(OpaqueId id)
{
	return mOpaqueStubsUsing.count(id);
}

OpaqueStub AppInstance::GetUsedOpaqueStub(OpaqueId id)
{
	return mOpaqueStubsUsing.at(id);
}

OpaqueAccess AppInstance::GetUsedOpaque(OpaqueId id)
{
	return mOpaqueAccessesUsing.at(id);
}

void AppInstance::ReleaseOpaqueStub(OpaqueId id)
{
	mOpaqueStubsUsing.erase(id);
}

void AppInstance::ReleaseOpaqueAccess(OpaqueId id)
{
	mOpaqueAccessesUsing.erase(id);
}
