#include "Opaques.hpp"

#include "Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClassInit.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueStub.hpp"

#include "Kros/Core/Symbolic/detail/ObjectDataMeta.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp"

#include "Kros/Core/Symbolic/detail/Serializers/Opaques.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Collections.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Types.hpp"

#include "Integers.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueStub Serializer<OpaqueStub>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	const auto id = Serializer<OpaqueId>::Read(data, meta);

	if (meta)
	{
		if (auto opaqueStub = meta->TryGetOpaqueStub(id))
			return OpaqueManager::UseStub(*opaqueStub);
	}

	return OpaqueManager::UseStub(id);
}

void Serializer<OpaqueStub>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, OpaqueStub obj)
{
	const auto id = obj.GetId();

	if (meta)
		meta->Add(move(obj));

	Serializer<OpaqueId>::Write(data, meta, id);
}

OpaqueAccess Serializer<OpaqueAccess>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	auto stub = Serializer<OpaqueStub>::Read(data, meta);

	if (meta)
	{
		if (auto opaqueAccess = meta->TryGetOpaqueAccess(stub.GetId()))
			return OpaqueManager::UseAccess(*opaqueAccess);
	}

	return OpaqueManager::UseAccess(move(stub));
}

void Serializer<OpaqueAccess>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, OpaqueAccess obj)
{
	auto stub = obj.GetStub();

	if (meta)
		meta->Add(move(obj));

	Serializer<OpaqueStub>::Write(data, meta, move(stub));
}

shared_ptr<Opaque> Serializer<shared_ptr<Opaque>>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return OpaqueManager::Use(Serializer<OpaqueAccess>::Read(data, meta));
}

void Serializer<shared_ptr<Opaque>>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, shared_ptr<Opaque> obj)
{
	Serializer<OpaqueAccess>::Write(data, meta, (OpaqueAccess)obj);
}

Opaque* Serializer<Opaque*>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return Serializer<shared_ptr<Opaque>>::Read(data, meta).get();
}

void Serializer<Opaque*>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, Opaque* obj)
{
	Serializer<shared_ptr<Opaque>>::Write(data, meta, OpaqueManager::Use(obj));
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
