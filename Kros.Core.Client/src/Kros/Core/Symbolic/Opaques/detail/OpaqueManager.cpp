#include <Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp>

#include <mutex>
#include <unordered_map>

#include <Kros/Core/Symbolic/Expression.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueConcreteConstructor.hpp>
#include <Kros/Core/Symbolic/Standard/Opaques.hpp>

#include "Kros/Core/detail/Channel.hpp"
#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueAccessImpl.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueStubImpl.hpp"

#include "OpaqueClassManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	recursive_mutex& GetOpaquesMutex()
	{
		static recursive_mutex gOpaquesMutex;
		return gOpaquesMutex;
	}

	// TODO: Replace with something like tbb::concurrent_unordered_map
	unordered_map<OpaqueId, weak_ptr<OpaqueStubImpl>>& GetOpaqueStubs()
	{
		static unordered_map<OpaqueId, weak_ptr<OpaqueStubImpl>> gOpaqueStubs;
		return gOpaqueStubs;
	}

	// TODO: Replace with something like tbb::concurrent_unordered_map
	unordered_map<OpaqueId, weak_ptr<OpaqueAccessImpl>>& GetOpaqueAccesses()
	{
		static unordered_map<OpaqueId, weak_ptr<OpaqueAccessImpl>> gOpaqueAccesses;
		return gOpaqueAccesses;
	}

	// TODO: Replace with something like tbb::concurrent_unordered_map
	unordered_map<OpaqueId, weak_ptr<Opaque>>& GetOpaques()
	{
		static unordered_map<OpaqueId, weak_ptr<Opaque>> gOpaques;
		return gOpaques;
	}

	shared_ptr<OpaqueStubImpl> TryGetOpaqueStub(OpaqueId id)
	{
		auto& opaqueStabs = GetOpaqueStubs();

		auto iter = opaqueStabs.find(id);
		if (iter != opaqueStabs.end())
			return iter->second.lock();
		else
			return nullptr;
	}

	shared_ptr<OpaqueAccessImpl> TryGetOpaqueAccess(OpaqueId id)
	{
		auto& opaqueAccesses = GetOpaqueAccesses();

		auto iter = opaqueAccesses.find(id);
		if (iter != opaqueAccesses.end())
			return iter->second.lock();
		else
			return nullptr;
	}

	shared_ptr<Opaque> GetOpaque(OpaqueId id)
	{
		auto& opaques = GetOpaques();

		auto iter = opaques.find(id);
		if (iter != opaques.end())
			return iter->second.lock();
		else
			return nullptr;
	}

	OpaqueId GetOpaqueClassOpaqueId()
	{
		static OpaqueId gOpaqueClassOpaqueId = Channel::GetCurrent()->GetOpaqueClassOpaqueId();

		return gOpaqueClassOpaqueId;
	}
}

void OpaqueManager::Provide(OpaqueStub stub)
{
	// TODO: Check if this client provides a Opaque Class of this object.
}

void OpaqueManager::Provide(OpaqueAccess access)
{
	// TODO: Check if this client provides a Opaque Class of this object.
}

OpaqueStub OpaqueManager::UseStub(OpaqueId id)
{
	{
		unique_lock lk { GetOpaquesMutex() };

		if (auto opaqueStub = TryGetOpaqueStub(id))
			return opaqueStub;
		else if (id == GetOpaqueClassOpaqueId())
		{
			auto opaque = (shared_ptr<Opaque>)OpaqueClass::symbolic_type();
			auto access = (OpaqueAccess)opaque;
			auto stub = access.GetStub();

			GetOpaqueStubs().emplace(id, (shared_ptr<OpaqueStubImpl>)stub);
			GetOpaqueAccesses().emplace(id, (shared_ptr<OpaqueAccessImpl>)access);
			GetOpaques().emplace(id, move(opaque));

			return stub;
		}
		else
		{
			opaqueStub = shared_ptr<OpaqueStubImpl>(new OpaqueStubImpl(id));
			GetOpaqueStubs().emplace(id, opaqueStub);

			return opaqueStub;
		}
	}
}

OpaqueStub OpaqueManager::UseStub(OpaqueStub stub)
{
	return stub;
}

OpaqueAccess OpaqueManager::UseAccess(OpaqueStub stub)
{
	const auto id = stub.GetId();

	{
		unique_lock lk { GetOpaquesMutex() };

		if (auto opaqueAccess = TryGetOpaqueAccess(id))
			return opaqueAccess;
		else
		{
			opaqueAccess = shared_ptr<OpaqueAccessImpl>(new OpaqueAccessImpl(move(stub)));
			GetOpaqueAccesses().emplace(id, opaqueAccess);

			return opaqueAccess;
		}
	}
}

OpaqueAccess OpaqueManager::UseAccess(OpaqueAccess access)
{
	return access;
}

OpaqueAccess OpaqueManager::Create(OpaqueConcreteConstructor constructor)
{
	return (OpaqueAccess)ThisContext::Evaluate(Invoke { Access { (Expression)Literal { move(constructor) }, Standard::ConcreteConstructor::Create::symbol() } });
}

shared_ptr<Opaque> OpaqueManager::Use(OpaqueAccess access)
{
	const auto id = access.GetId();

	{
		unique_lock lk { GetOpaquesMutex() };

		if (auto opaque = GetOpaque(id))
			return opaque;
		else
		{
			opaque = OpaqueClassManager::Use(move(access));
			GetOpaques().emplace(id, opaque);

			return opaque;
		}
	}
}

shared_ptr<Opaque> OpaqueManager::Use(Opaque* obj)
{
	return Use((OpaqueAccess)obj);
}

void OpaqueManager::ReleaseStub(OpaqueId id)
{
	// TODO: This still might not be threadsafe.
	{
		unique_lock lk { GetOpaquesMutex() };
		GetOpaqueStubs().erase(id);
	}

	Channel::GetCurrent()->ReleaseOpaqueStub(id);
}

void OpaqueManager::ReleaseAccess(OpaqueId id)
{
	// TODO: This still might not be threadsafe.
	{
		unique_lock lk { GetOpaquesMutex() };
		GetOpaqueAccesses().erase(id);
	}

	Channel::GetCurrent()->ReleaseOpaqueAccess(id);
}
