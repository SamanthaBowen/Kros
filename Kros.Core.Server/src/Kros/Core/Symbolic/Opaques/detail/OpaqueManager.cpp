/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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

OpaqueAccess OpaqueManager::UseAccess(OpaqueStub stub)
{
	if (const auto& appInstance = AppInstance::GetCurrent())
		return appInstance->GetUsedOpaque(stub.GetId());
	else
		return (OpaqueAccess)Opaque::Get(stub.GetId());
}

OpaqueAccess OpaqueManager::Create(OpaqueConcreteConstructor constructor)
{
	auto opaque = OpaqueClassManager::Construct(move(constructor));
	opaque->Initialize();

	return opaque;
}

shared_ptr<Opaque> OpaqueManager::GetOpaque(OpaqueAccess access)
{
	return access.mImpl;
}

shared_ptr<Opaque> OpaqueManager::GetOpaque(Opaque* obj)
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
