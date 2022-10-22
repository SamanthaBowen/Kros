#include "Opaque.hpp"

#include "Kros/Core/Symbolic/OpaqueClassInfo.hpp"

#include "Kros/Core/Symbolic/detail/ObjectDataExtra.hpp"
#include "Kros/Core/Symbolic/detail/OpaqueManager.hpp"
#include "Kros/Core/Symbolic/detail/OpaqueStub.hpp"

#include "Kros/Core/Symbolic/detail/Serializers/Opaques.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Collections.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Types.hpp"

#include "Integers.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

shared_ptr<Opaque> Serializer<shared_ptr<Opaque>>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	const auto id = Serializer<OpaqueId>::Read(data, extra);

	if (extra)
	{
		for (const auto& opaqueStub : extra->OpaqueStubs)
		{
			if (opaqueStub->GetId() == id)
				return OpaqueManager::Use(opaqueStub.get());
		}
	}

	return OpaqueManager::Use(id);
}

void Serializer<shared_ptr<OpaqueStub>>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, shared_ptr<OpaqueStub> obj)
{
	if (extra)
		extra->OpaqueStubs.push_back(obj);

	// TODO: Provide in Channel instead of here.
	Serializer<OpaqueId>::Write(data, extra, obj->GetId());
}

Opaque* Serializer<Opaque*>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	return Serializer<shared_ptr<Opaque>>::Read(data, extra).get();
}

void Serializer<Opaque*>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, Opaque* obj)
{
	Serializer<shared_ptr<OpaqueStub>>::Write(data, extra, OpaqueManager::UseStub(obj));
}

OpaqueClassInfo Serializer<OpaqueClassInfo>::Read(array_view<uint8_t>& data, const ObjectDataExtra* extra)
{
	auto directBases = Serializer<set<OpaqueClass>>::Read(data, extra);

	return OpaqueClassInfo(move(directBases));
}

void Serializer<OpaqueClassInfo>::Write(vector<uint8_t>& data, ObjectDataExtra* extra, const OpaqueClassInfo& obj)
{
	Serializer<set<OpaqueClass>>::Write(data, extra, obj.DirectBases);
}
