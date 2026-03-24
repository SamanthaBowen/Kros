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

#include "Kros/Core/detail/ThisRuntime.hpp"

#include "OpaqueManagerImpl.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	OpaqueManagerImpl& GetOpaqueManagerImpl()
	{
		return ThisRuntime::detail::GetOpaqueManagerImpl();
	}
}

void OpaqueManager::Provide(OpaqueStub stub)
{
	// Do nothing, since Stubs are always provided by the Core Server.
}

void OpaqueManager::Provide(OpaqueAccess access)
{
	GetOpaqueManagerImpl().Provide(move(access));
}

OpaqueStub OpaqueManager::UseStub(OpaqueId id)
{
	return GetOpaqueManagerImpl().UseStub(id);
}

OpaqueAccess OpaqueManager::UseAccess(OpaqueStub stub)
{
	return GetOpaqueManagerImpl().UseAccess(move(stub));
}

OpaqueAccess OpaqueManager::Create(OpaqueConcreteConstructor constructor)
{
	return GetOpaqueManagerImpl().Create(move(constructor));
}

shared_ptr<Opaque> OpaqueManager::GetOpaque(OpaqueAccess access)
{
	return GetOpaqueManagerImpl().GetOpaque(move(access));
}

shared_ptr<Opaque> OpaqueManager::GetOpaque(Opaque* obj)
{
	return GetOpaque((OpaqueAccess)obj);
}

void OpaqueManager::ReleaseStub(OpaqueId id)
{
	GetOpaqueManagerImpl().ReleaseStub(id);
}

void OpaqueManager::ReleaseAccess(OpaqueId id)
{
	GetOpaqueManagerImpl().ReleaseAccess(id);
}
