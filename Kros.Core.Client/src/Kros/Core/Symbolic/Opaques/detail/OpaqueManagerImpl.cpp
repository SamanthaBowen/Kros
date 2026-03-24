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

#include "OpaqueManagerImpl.hpp"

#include <Kros/Core/Symbolic/Expression.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConcreteConstructor.hpp>
#include <Kros/Core/Symbolic/Standard/Opaques.hpp>

#include "Kros/Core/detail/ThisRuntime.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueAccessImpl.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueStubImpl.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueProcFuncImpl.hpp"

#include "OpaqueClassManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

OpaqueManagerImpl::OpaqueManagerImpl()
{
}

shared_ptr<OpaqueStubImpl> OpaqueManagerImpl::TryGetOpaqueStubImpl(OpaqueId id)
{
	auto iter = mOpaqueStubs.find(id);
	if (iter != mOpaqueStubs.end())
		return iter->second.lock();
	else
		return nullptr;
}

shared_ptr<OpaqueAccessImpl> OpaqueManagerImpl::TryGetOpaqueAccessImpl(OpaqueId id)
{
	auto iter = mOpaqueAccesses.find(id);
	if (iter != mOpaqueAccesses.end())
		return iter->second.lock();
	else
		return nullptr;
}

shared_ptr<Opaque> OpaqueManagerImpl::TryGetOpaque(OpaqueId id)
{
	auto iter = mOpaques.find(id);
	if (iter != mOpaques.end())
		return iter->second.lock();
	else
		return nullptr;
}

bool OpaqueManagerImpl::GetIsThisRuntimeProvided(const shared_ptr<Opaque>& opaque)
{
	if (auto opaqueProcFuncImpl = dynamic_cast<const OpaqueProcFuncImpl*>(opaque.get()))
		return opaqueProcFuncImpl->GetIsThisRuntimeProvided();
	else
		return false;
}

void OpaqueManagerImpl::Provide(OpaqueAccess access)
{
	auto opaque = access.GetOpaque();

	if (GetIsThisRuntimeProvided(opaque))
	{
		unique_lock lk { mOpaquesMutex };

		mOpaquesProvided.emplace(access.GetId(), move(opaque));
	}
}

void OpaqueManagerImpl::Unprovide(OpaqueId id)
{
	bool stillProviding;

	{
		unique_lock lk { mOpaquesMutex };

		mOpaquesProvided.erase(id);

		stillProviding = mOpaquesProvided.size() > 0;
	}

	if (!stillProviding)
		mOpaquesProvisionsStoppedCv.notify_all();
}

void OpaqueManagerImpl::WaitWhileProviding()
{
	unique_lock lk { mOpaquesMutex };

	while (mOpaquesProvided.size() > 0)
		mOpaquesProvisionsStoppedCv.wait(lk);
}

OpaqueStub OpaqueManagerImpl::UseStub(OpaqueId id)
{
	unique_lock lk { mOpaquesMutex };

	if (auto opaqueStub = TryGetOpaqueStubImpl(id))
		return opaqueStub;
	else if (id == ThisRuntime::detail::GetOpaqueClassOpaqueId())
	{
		auto opaque = (shared_ptr<Opaque>)OpaqueClass::symbolic_type();
		auto access = (OpaqueAccess)opaque;
		auto stub = access.GetStub();

		mOpaqueStubs.emplace(id, (shared_ptr<OpaqueStubImpl>)stub);
		mOpaqueAccesses.emplace(id, (shared_ptr<OpaqueAccessImpl>)access);
		mOpaques.emplace(id, move(opaque));

		return stub;
	}
	else
	{
		opaqueStub = shared_ptr<OpaqueStubImpl>(new OpaqueStubImpl(id));
		mOpaqueStubs.emplace(id, opaqueStub);

		return opaqueStub;
	}
}

OpaqueAccess OpaqueManagerImpl::UseAccess(OpaqueStub stub)
{
	const auto id = stub.GetId();

	{
		unique_lock lk { mOpaquesMutex };

		if (auto opaqueAccess = TryGetOpaqueAccessImpl(id))
			return opaqueAccess;
		else
		{
			opaqueAccess = shared_ptr<OpaqueAccessImpl>(new OpaqueAccessImpl(move(stub)));
			mOpaqueAccesses.emplace(id, opaqueAccess);

			return opaqueAccess;
		}
	}
}

OpaqueAccess OpaqueManagerImpl::Create(OpaqueConcreteConstructor constructor)
{
	return object_cast<OpaqueAccess>(ThisContext::Evaluate(Invoke { Access { (Expression)Literal { move(constructor) }, Standard::ConcreteConstructor::Create::symbol() } }));
}

shared_ptr<Opaque> OpaqueManagerImpl::GetOpaque(OpaqueAccess access)
{
	const auto id = access.GetId();

	{
		unique_lock lk { mOpaquesMutex };

		if (auto opaque = TryGetOpaque(id))
			return opaque;
		else
		{
			opaque = OpaqueClassManager::Use(move(access));
			mOpaques.emplace(id, opaque);

			return opaque;
		}
	}
}

void OpaqueManagerImpl::ReleaseStub(OpaqueId id)
{
	// TODO: This still might not be threadsafe.
	{
		unique_lock lk { mOpaquesMutex };
		mOpaqueStubs.erase(id);
	}

	ThisRuntime::detail::ReleaseOpaqueStub(id);
}

void OpaqueManagerImpl::ReleaseAccess(OpaqueId id)
{
	// TODO: This still might not be threadsafe.
	{
		unique_lock lk { mOpaquesMutex };
		mOpaqueAccesses.erase(id);
	}

	ThisRuntime::detail::ReleaseOpaqueAccess(id);
}
