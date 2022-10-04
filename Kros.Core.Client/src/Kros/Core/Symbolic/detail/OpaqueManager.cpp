#include <Kros/Core/Symbolic/detail/OpaqueManager.hpp>

#include <mutex>
#include <unordered_map>

#include "Kros/Core/detail/Channel.hpp"
#include "Kros/Core/Symbolic/Opaque.hpp"

#include "OpaqueFactoryManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	recursive_mutex& GetOpaquesMutex()
	{
		static recursive_mutex gOpaquesMutex;
		return gOpaquesMutex;
	}

	// TODO: Replace with something like tbb::concurrent_unordered_map
	unordered_map<OpaqueId, weak_ptr<OpaqueStub>>& GetOpaqueStubs()
	{
		static unordered_map<OpaqueId, weak_ptr<OpaqueStub>> gOpaqueStubs;
		return gOpaqueStubs;
	}

	// TODO: Replace with something like tbb::concurrent_unordered_map
	unordered_map<OpaqueId, weak_ptr<Opaque>>& GetOpaques()
	{
		static unordered_map<OpaqueId, weak_ptr<Opaque>> gOpaques;
		return gOpaques;
	}

	shared_ptr<OpaqueStub> GetOpaqueStub(OpaqueId id)
	{
		auto& opaqueStabs = GetOpaqueStubs();

		auto iter = opaqueStabs.find(id);
		if (iter != opaqueStabs.end())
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

OpaqueId OpaqueManager::GetId(Opaque* obj)
{
	return obj->__Kros_Stub->GetId();
}

OpaqueClass OpaqueManager::GetClass(Opaque* obj)
{
	return UseStub(obj)->GetClass();
}

void OpaqueManager::Provide(shared_ptr<Opaque> obj)
{
	// TODO: Check if this client provides a Opaque Class of this object.
}

shared_ptr<OpaqueStub> OpaqueManager::UseStub(OpaqueId id)
{
	{
		unique_lock lk { GetOpaquesMutex() };

		if (auto opaqueStub = GetOpaqueStub(id))
			return opaqueStub;
		else if (id == GetOpaqueClassOpaqueId())
			return UseStub(Use(id).get());
		else
		{
			opaqueStub = shared_ptr<OpaqueStub>(new OpaqueStub(id));
			GetOpaqueStubs().emplace(id, opaqueStub);

			return opaqueStub;
		}
	}
}

shared_ptr<Opaque> OpaqueManager::Use(OpaqueId id)
{
	{
		unique_lock lk { GetOpaquesMutex() };

		if (auto opaque = GetOpaque(id))
			return opaque;
		else if (id == GetOpaqueClassOpaqueId())
		{
			opaque = OpaqueClass::symbolic_type();
			GetOpaques().emplace(id, opaque);

			return opaque;
		}
		else
		{
			opaque = OpaqueFactoryManager::Use(UseStub(id));
			GetOpaques().emplace(id, opaque);

			return opaque;
		}
	}
}

shared_ptr<OpaqueStub> OpaqueManager::UseStub(Opaque* obj)
{
	return obj->__Kros_Stub;
}

shared_ptr<Opaque> OpaqueManager::Use(OpaqueStub* stub)
{
	return Use(stub->GetId());
}

shared_ptr<Opaque> OpaqueManager::Use(Opaque* obj)
{
	return Use(GetId(obj));
}

void OpaqueManager::Release(OpaqueId id)
{
	// TODO: This still might not be threadsafe.
	{
		unique_lock lk { GetOpaquesMutex() };
		GetOpaques().erase(id);
		GetOpaqueStubs().erase(id);
	}

	Channel::GetCurrent()->ReleaseOpaque(id);
}
