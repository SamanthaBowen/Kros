#include "OpaqueManagerImpl.hpp"

#include <Kros/Core/Symbolic/Expression.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConcreteConstructor.hpp>
#include <Kros/Core/Symbolic/Standard/Opaques.hpp>

#include "Kros/Core/detail/ThisRuntime.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueAccessImpl.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueStubImpl.hpp"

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

void OpaqueManagerImpl::Provide(OpaqueStub stub)
{
	// TODO: Check if this client provides a Opaque Class of this object.
}

void OpaqueManagerImpl::Provide(OpaqueAccess access)
{
	// TODO: Check if this client provides a Opaque Class of this object.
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
