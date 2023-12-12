#include <Kros/Core/Symbolic/detail/ObjectDataMeta.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

optional<OpaqueAccess> ObjectDataMeta::TryGetOpaqueAccess(OpaqueId id) const
{
	for (const auto& access : mOpaqueAccesses)
	{
		if (access.GetId() == id)
			return access;
	}

	return nullopt;
}

optional<OpaqueStub> ObjectDataMeta::TryGetOpaqueStub(OpaqueId id) const
{
	for (const auto& stub : mOpaqueStubs)
	{
		if (stub.GetId() == id)
			return stub;
	}

	return nullopt;
}

void ObjectDataMeta::Add(OpaqueAccess access)
{
	mOpaqueAccesses.push_back(move(access));
}

void ObjectDataMeta::Add(OpaqueStub stub)
{
	mOpaqueStubs.push_back(move(stub));
}
