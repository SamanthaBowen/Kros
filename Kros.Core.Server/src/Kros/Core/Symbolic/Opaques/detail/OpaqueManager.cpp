#include <Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp>

#include "Kros/Core/Applications/AppInstance.hpp"
#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueStubImpl.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

void OpaqueManager::Provide(OpaqueStub stub)
{
	if (const auto& appInstance = AppInstance::GetCurrent())
		appInstance->UseOpaqueStub(move(stub));
}

void OpaqueManager::Provide(OpaqueAccess access)
{
	if (const auto& appInstance = AppInstance::GetCurrent())
		appInstance->UseOpaque(move(access));
}

OpaqueStub OpaqueManager::UseStub(OpaqueId id)
{
	if (const auto& appInstance = AppInstance::GetCurrent())
		return appInstance->GetUsedOpaqueStub(id);
	else
		return OpaqueStubImpl::Get(id);
}

OpaqueStub OpaqueManager::UseStub(OpaqueStub stub)
{
	if (const auto& appInstance = AppInstance::GetCurrent())
		return appInstance->GetUsedOpaqueStub(stub.GetId());
	else
		return stub;
}

OpaqueAccess OpaqueManager::UseAccess(OpaqueStub stub)
{
	if (const auto& appInstance = AppInstance::GetCurrent())
		return appInstance->GetUsedOpaque(stub.GetId());
	else
		return (OpaqueAccess)Opaque::Get(stub.GetId());
}

OpaqueAccess OpaqueManager::UseAccess(OpaqueAccess access)
{
	if (const auto& appInstance = AppInstance::GetCurrent())
		return appInstance->GetUsedOpaque(access.GetId());
	else
		return access;
}

OpaqueAccess OpaqueManager::Create(OpaqueConcreteConstructor constructor)
{
	auto opaque = OpaqueClassManager::Construct(move(constructor));
	opaque->GetStub().mImpl->Initialize(opaque);

	return opaque;
}

shared_ptr<Opaque> OpaqueManager::Use(OpaqueAccess access)
{
	return UseAccess(access).mImpl;
}

shared_ptr<Opaque> OpaqueManager::Use(Opaque* obj)
{
	return obj->shared_from_this();
}

void OpaqueManager::ReleaseStub(OpaqueId id)
{
	return AppInstance::GetCurrent()->ReleaseOpaqueStub(id);
}

void OpaqueManager::ReleaseAccess(OpaqueId id)
{
	return AppInstance::GetCurrent()->ReleaseOpaqueAccess(id);
}
