#include <Kros/Core/Symbolic/detail/OpaqueManager.hpp>

#include "Kros/Core/Applications/AppInstance.hpp"
#include "Kros/Core/Symbolic/Opaque.hpp"

#include "OpaqueStub.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClass OpaqueManager::GetClass(Opaque* obj)
{
	return obj->GetClass();
}

void OpaqueManager::Provide(shared_ptr<Opaque> obj)
{
	if (const auto& appInstance = AppInstance::GetCurrent())
		appInstance->UseOpaque(move(obj));
}

shared_ptr<OpaqueStub> OpaqueManager::UseStub(OpaqueId id)
{
	return Use(id);
}

shared_ptr<Opaque> OpaqueManager::Use(OpaqueId id)
{
	if (const auto& appInstance = AppInstance::GetCurrent())
		return appInstance->GetUsedOpaque(id);
	else
		return Opaque::Get(id)->shared_from_this();
}

shared_ptr<OpaqueStub> OpaqueManager::UseStub(Opaque* obj)
{
	return obj->shared_from_this();
}

shared_ptr<Opaque> OpaqueManager::Use(OpaqueStub* stub)
{
	return stub->shared_from_this();
}

void OpaqueManager::Release(OpaqueId id)
{
	return AppInstance::GetCurrent()->ReleaseOpaque(id);
}
