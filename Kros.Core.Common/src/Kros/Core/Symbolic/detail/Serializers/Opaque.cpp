#include "Opaque.hpp"

#include "Kros/Core/Symbolic/OpaqueClassInfo.hpp"

#include "Kros/Core/Symbolic/detail/ObjectDataMeta.hpp"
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

shared_ptr<Opaque> Serializer<shared_ptr<Opaque>>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	const auto id = Serializer<OpaqueId>::Read(data, meta);

	if (meta)
	{
		for (const auto& opaqueStub : meta->OpaqueStubs)
		{
			if (opaqueStub->GetId() == id)
				return OpaqueManager::Use(opaqueStub.get());
		}
	}

	return OpaqueManager::Use(id);
}

void Serializer<shared_ptr<OpaqueStub>>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, shared_ptr<OpaqueStub> obj)
{
	if (meta)
		meta->OpaqueStubs.push_back(obj);

	// TODO: Provide in Channel instead of here.
	Serializer<OpaqueId>::Write(data, meta, obj->GetId());
}

Opaque* Serializer<Opaque*>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return Serializer<shared_ptr<Opaque>>::Read(data, meta).get();
}

void Serializer<Opaque*>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, Opaque* obj)
{
	Serializer<shared_ptr<OpaqueStub>>::Write(data, meta, OpaqueManager::UseStub(obj));
}

OpaqueClassInfo Serializer<OpaqueClassInfo>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto directBases = Serializer<set<OpaqueClass>>::Read(data, meta);

	return OpaqueClassInfo(move(directBases));
}

void Serializer<OpaqueClassInfo>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueClassInfo& obj)
{
	Serializer<set<OpaqueClass>>::Write(data, meta, obj.DirectBases);
}
